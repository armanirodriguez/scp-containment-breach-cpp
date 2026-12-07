#!/usr/bin/env python3
r"""extract.py - moves the branches of a dispatch chain into handler functions and proves the move.

Python 3.11, standard library only; uses the tokenizer and chunker of tokdiff.py (same directory).

    extract.py survey FILE FUNCTION [KEYEXPR]     lists the chains of a function; changes nothing
    extract.py apply JOB ROOT [--dry-run]         does the extraction of JOB in the tree ROOT, then proves it
    extract.py verify OLD_TREE NEW_TREE JOB       proves an extraction from two trees alone; writes nothing
    extract.py analyse ROOT FILE FUNCTION STRUCT [--write]
                                                  which members of a scratch struct can be handler locals (M32)

Exit code 0 = proven (survey: listed), 1 = not proven or refused, 2 = usage or internal error. The last
output line of apply and verify is "EXTRACT: PROVEN n branches ..." or "EXTRACT: FAILED ..." ("EXTRACT: ERROR
..." with exit code 2). apply plans everything in memory, proves the planned result against the old files
and writes only when it is proven: a refusal or a failed proof writes nothing. If a file cannot be written,
the files already written are put back, the directories made are removed, and the last line is "EXTRACT: ERROR cannot write the result ..."
(exit code 2, no "PROVEN" line). The tool does not format;
run clang-format afterwards and verify again: the proof compares tokens (comments are tokens), not text.
verify needs the tree as it was before this one job: for the batches of one chain keep the state before each
batch (a worktree of the parent commit) and verify each batch against its own predecessor.

survey lists the chains of the function on KEYEXPR (without it: every switch and every if chain with two
literal keys or more; an if chain on named constants only is found only with KEYEXPR), and for each branch its keys, lines, size, how it ends, the jumps that leave the chain, the
variables of the function it uses, a PROBLEM line for everything that makes it not extractable and a note
for statements that are never reached; "accounted" shows that branches + frame are the whole statement.
apply and verify report, per branch: keys, old lines, handler, target file and line, the members it binds,
every substitution with its old and new line; then notes, totals, the files written, the verdict.

WHAT IT DOES

A chain selects one branch by a key. apply cuts the chosen branches out of their function and makes each
one a handler function in a target file: the comments that stood directly above the branch, the signature
of the job with the handler's name, one binding line per scratch member the body mentions
("int &i = s.i;"), the body token for token apart from the substitutions below. It appends one registration
line per key to a registration function, writes the scratch struct, and puts the job's replacement text
where the first extracted branch stood. A person writes the registry types and the replacement (the lookup).

CHAIN SHAPES (found by statement structure, never by comments)
  flat      do { if (KEY == "a") { ... break; } if (KEY == "b") { ... break; } } while (0);
            every statement of the do block is an if without else; a branch must end in break (or return /
            goto, or an if / else whose parts all end so), else it would go on to the next test.
            (UpdateEvents, FillRoom)
  elseif    if (KEY == "a" || KEY == "b") { ... } else if (KEY == "c") { ... } else { ... }
            also with a selector: if (std::string sel = Lower(x); sel == "a") { ... } else if (sel == "b") ...
            (the key is then "sel"; the init statement belongs to the head of the first branch). One if
            without else is a chain of one branch. (UpdateConsole, DrawGUI, Use914, QuickLoadEvents, ...)
            When the first branch goes, its init statement goes to the branch that becomes the first; if
            none is left, the replacement must start with "if (INIT;" (the tool checks the tokens), except
            that an init statement that only declares the key may be left to the replacement (a note
            says so: it has to evaluate the selector itself, once).
  series    if (KEY == "a") { ... } if (KEY == "b") { ... }     consecutive ifs without else on one key
            (InitNewGame). Equal to a lookup only if no body changes the key: a body (of any branch, also
            one that stays) that assigns the key expression, a leading part of it (the "e" of "e->name"), a
            member or element of it, however written ("(*e).name", "e[0].name", "::g" for "g"), or a name
            that stands elsewhere in it (the "i" of "a[i]") is refused, and so is a body with a macro of the
            tree whose body holds an assignment; a call, a reference or another pointer that changes it is
            not seen (said in the report). An if with an init statement is no branch of a series the tool
            extracts. In a later batch (replacement_placed) the lookup that stands between the ifs counts
            as one of them (it is found when it is one if without else). Without replacement_placed every
            statement in the block of the series (or of the one if a series left) that is no branch,
            compares no key and uses the key expression is refused: it may be that lookup, and a second
            one would run the handlers twice. An if or a loop is judged by its head, any other statement
            by all of it, a declaration aside (a replacement declares nothing at its top level); so
            "if (ready) lookup(k);" is not seen. Braces around the chain keep a statement that is no
            lookup out of its block.
  switch    switch (KEY) { case A: case B: { ... break; } case C: ...; break; default: ... }
            several labels may share one body; a body is one braced block (its braces go) or the statements
            up to the next label. (UpdateNPCs, CreateNPC, NPCSpeedChange, UpdateMTFUnit)
The final else and default have no key and stay. A key is a plain string literal, a number, a character
literal or a named constant (an identifier, A::B; not a name the function declares, also in a statement the
tool cannot read such as a local enum: a registration line at file level cannot name that; and not a macro
of the tree, whose body the tool does not read). A condition is
pure if it is KEY == key joined by "||" (parentheses allowed) and nothing else. Keys are compared by value,
the way the comparison of the chain compares them: "ab" and "a\x62" are one key, and so are 10, 0xA, 012, 'A'
and 65 (named constants: by their spelling). A key whose comparison depends on more than its value is
refused, in any branch of the chain: a string with \0 (std::string == const char * stops there), \u or an
escape above \xff; a number with a suffix, a fraction or exponent, or a value beyond 2^24 = 16777216 (a
float key would merge it with a neighbour: 16777217 == 16777216.0f; beyond int the usual arithmetic
conversions decide: n == 0xFFFFFFFF matches -1); a character literal with a prefix (L'a'), of two
characters ('ab') or above 127 (char may be signed). An if chain that compares the key with named constants
and with literals is refused (the tool cannot tell whether KB equals "b"); a switch may mix numbers and
constants (the compiler refuses two labels of one value). Two named constants of one value in an if chain
are not seen.
The chain must be a statement of a block: as the unbraced body of an if, an else or a loop it is refused
(put braces around it first; a label in between does not change that: "else L: if ..." is refused too).
The function must stand at file level, outside every #if block, and be no member function, no template and
no overload (overloads cannot be told apart: rename one first); no "using namespace", "using enum" or
"using A::b;" may stand before it at file level of its file, and no "using" other than a type alias ("using
T = ...;": not "using namespace", "using enum", "using A::b;") and no namespace alias may stand in it before
the chain: a handler is written at file level. For the same reason a body may not name what its file
declares at file level before the function in a way only that file sees (static, const, in an anonymous
namespace, a type, a typedef, an alias): the handler file sees none of it, or another one; a function or
variable the file declares otherwise gets a note (the handler file must see the same declaration, from a
header: an overload there would take the call). No pragma other than once, warning, region, endregion,
comment and message (float_control, fp_contract, fenv_access, optimize ...) may stand before the function in
its file (its head included: "FP_FAST int f()") or anywhere in a target file that exists, also as a pragma
operator or a macro of the tree that expands to one: the handlers would be compiled in another way.
Statements are read the way the compiler reads them where it matters for the jumps: a label (goto, case,
default) labels the statement after it ("if (c) L: break;" ends in a break only when c holds), and a label
inside a nested statement still counts as one the code can jump to. An attribute or a pragma (_Pragma,
__pragma) is read only before a declaration or an expression: one before a label, a block or a statement
word is refused. A statement that holds a macro of the tree (macros_from) is one the tool cannot read: it
may hide a label, a jump or a declaration (an extracted body that holds one is refused); the statement
right after an else-if chain or a series may not be one either: it may be an "else" ("#define ELSE else")
that continues the last if of the chain.
Every text of the job that becomes code (handler.signature, the subst texts, the replacement, register.line,
register.alias, register.signature) must hold no macro of the tree (refused), no preprocessor directive, no
pragma operator (__pragma, _Pragma: it acts like a directive) and no "> >" (job errors;
clang-format writes ">>", and verify after formatting would fail: write ">>"); source.key must hold no
macro of the tree either.

THE JOB FILE (JSON; an unknown field, a field of the wrong JSON type or a bad path is "EXTRACT: ERROR job:
..." with exit code 2; a field that is null counts as absent)
  source.file         the file of the chain. Every path of the job (macros_from too) is relative to the tree,
                      in ASCII, with "/" and in its shortest form (no "./", "//", ".."); two paths of one job
                      that differ only in the case of their letters are refused (on Windows they are one
                      file), and so is a part that Windows reads as another name: a "." or blank at its
                      end, a device name (nul), "~" and a digit (a short name), a character Windows does
                      not allow
  source.function     the function that holds it (name or Class::name; must be one function of the file)
  source.key          the key expression as written in the conditions ("e->EventName", "sel") or in the
                      switch head ("n->NPCtype"). For an if chain it must not hold, outside brackets, an
                      operator that binds less tightly than == (&, ^, |, &&, ||, ?:, an assignment, a
                      comma): "x & 0xF == 1" is x & (0xF == 1). Parenthesise it, in the code and the job.
                      An if chain of two tests or more whose key holds a call ("f(x)", "f<T>()", "Gen{}()"),
                      ++, -- or an assignment is refused: the chain evaluates it at each test, a lookup once
                      (an else-if chain can get a selector first, "if (auto sel = f(x); sel == ...)", which is
                      the same only if f(x) has no side effect and gives one value at every test: not Rand; a
                      series on Rand(2) is no dispatch at all: each if may match on its own).
  source.first_key    optional: the chain whose first branch with a key has this key, if the function has
                      several chains on source.key (nested chains count). If it matches none, the refusal lists
                      the chains there are, each with its source.index and first key.
  source.index        optional: or the n-th of them, from 0, in source order, each chain followed by the chains
                      nested in it (a nested chain comes before the next outer one); after first_key, if both are
                      given: the n-th of the chains with that first key. Without both the chain is the one that
                      is not nested in another; if there are several, the refusal lists them all with their index.
  source.includes     optional: lines '#include "file"' or '#include <file>' the source file needs for the
                      replacement and the scratch object (the registry header, the scratch header). Each line
                      the file does not have yet (compared without blanks) is put after its last #include
                      before the function that stands at file level: outside every #if block (the include
                      guard aside), namespace block, extern "C" block and declaration ("int t[] = {
                      #include "t.inc" };"); proof 2 accounts for them. A file with no such #include is
                      refused, and so is one whose last such #include line holds a comment.
  branches            "all" (every branch that is extractable by key: keys, a pure condition, no init
                      statement of its own; the others stay and a note lists them) or a list of keys as the
                      source spells them (a JSON number is its text); naming one key of a branch takes the
                      branch with all its keys. The rest stays behind.
  handler.signature   the handler's head with NAME for its name:
                      "static EventFlow NAME(Ref<Event> &e, Game &g, EventScratch &s)"
                      The scratch object is taken as "STRUCT &name". If the result type is not void, a body
                      that can run off its end needs subst.end. NAME must stand in the code (not in a
                      comment or a literal); nothing may follow the parameter list and no attribute or
                      linkage may stand before NAME (noexcept, throw(), [[noreturn]], __declspec,
                      __attribute__, extern "C" change what a body that throws does; plain "extern" is
                      refused too). A signature that ends in a // comment is a job error (the "{" the
                      tool writes after it would stand in the comment); register.signature likewise.
  handler.params      names the handler receives that mean the dispatcher's variable of that name (e, n,
                      r, item ...). They are never bound. Every other parameter name of the signature must
                      not occur in a body at all (it would capture another variable). Take them by
                      reference: a parameter by value is a copy, so a body that assigns it (or a member or
                      element of it) is refused, and otherwise a note says that the tool looked for =, ++
                      and -- only. Two different built-in types ("float" in the dispatcher, "int" in the
                      signature) are refused (the handler would work on a converted copy); a note says when
                      the signature spells the type otherwise in any other way. Refused too: an array (in
                      the dispatcher or the signature: an array parameter is a pointer), another number of
                      "*", a variable declared in a statement the tool cannot read, a variable declared
                      inside the chain (between the cases of the switch: where the lookup stands, that
                      name is another variable).
  handler.prefix      the name rule: prefix + the first key in PascalCase ("room2sl" -> updateRoom2sl)
  handler.names       {key: name} for keys the rule cannot name or should not ("173": "updateScp173")
  handler.file        target file of the handlers; handler.files {key: file} for single keys
                      Both tables are looked up by the first key of a branch: an entry for a further key
                      of a branch is refused; one for a key the chain does not have (any more) gets a note.
  handler.includes    include lines for a target file the tool has to create (each one line '#include "file"'
                      or '#include <file>', as in source.includes; scratch.includes and register.includes
                      too). A new file starts with
                      "#pragma once" if it is a header, then the include lines the job gives for what the
                      file holds (scratch.includes, handler.includes, register.includes), each once; it gets
                      the line ends of the source file. Texts of the job are written with "\n".
  scratch.struct      name of the scratch struct;  scratch.file  the file its definition is written to
  scratch.param       the name of the scratch parameter in handler.signature
  scratch.instance    the name of the scratch object in the dispatcher (default: scratch.param); all three
                      are plain identifiers. If the instance has another name than the parameter, a body
                      that mentions the instance is refused (in the handler that name means something else).
  scratch.mode        "own": the struct owns the values; the dispatcher's declarations are replaced by
                      "STRUCT s;" and binding lines, so the code that stays compiles unchanged.
                      "refs": the locals stay; the struct has reference members and "STRUCT s{a, b};" is
                      put directly before the chain.
                      The handlers take the object, so it is declared also when no body needs a member
                      (and the struct is written, empty): mode "refs" "STRUCT s{};" before the chain, mode
                      "own" "STRUCT s;" as the first statement of the function body (a later batch then
                      needs its members in that block, after it).
  scratch.includes    include lines for a scratch file the tool has to create
  subst.*             every text is a sequence of whole statements (checked; a // comment may end it) with no
                      label, and no break, continue or goto that a statement of the text does not own (a
                      loop or switch of the text): a jump would leave before the text ends, a label would
                      become one of the body ("default: return x;" in a switch of the body). The
                      text for a jump (subst.break, subst.goto, subst.return) must end in a return on every
                      path (a break, continue, goto, ";" or "{}" would let the body run on past the place of
                      the jump) and must not declare a name at its top level (write "{ T x = ...; return x; }");
                      where the jump is the unbraced body of an if or a loop ("if (x) break;") it must be
                      exactly one statement (an expression, a jump or a block, no if or loop).
  subst.end           text appended to every body: for a flat chain or a switch it takes the place of the
                      break that ends the branch ("return EventFlow::Next;"; "" or absent = nothing). If
                      the result type of the handler is not void it must end in a return on every path.
  subst.break         text for a break inside the body that leaves the chain (not one of a loop or switch
                      inside the body). In an elseif chain or a series such a break leaves a loop of the
                      dispatcher: the text must mean that.
  subst.goto          {label: text} for "goto label;"
  subst.return        text for "return;" (a return with a value is always refused). A note names every return
                      and goto a text replaces, with what it meant there (in a void handler a "return;"
                      ends only the handler: the dispatcher goes on after the lookup).
  subst.drop          [{"line": n, "text": "return;"}] statements to drop as unreachable, by the line of
                      their first token in the old source ("text" optional, compared without blanks). The
                      tool checks that each directly follows an unconditional break, return, goto or
                      continue in the same block, neither is nor holds a label (a label can be reached), and
                      does not declare a name (or may: a statement the tool cannot read), because the
                      statements after it, reached through a label, see that declaration. One line listed
                      twice (with no text, or with the same text) is a job error.
  replacement         text that takes the place of the first extracted branch ("" = nothing). It must be
                      whole statements (balanced, no loop or if without its statement), with no goto label
                      anywhere, no declaration (or statement the tool cannot read) at its top level (the
                      code after it would see the name: declare in the head of an if or in a block), no
                      case or default label inside a statement of its own that no switch of its own owns
                      (it would take keys of the switch around it), and no case or default label at its
                      top level, except in a switch: there it starts with a
                      case or default label, its case labels are exactly the extracted keys unless it has
                      a default label, and if a case that stays comes after it, it must not run off its end
                      (end it in break, return or goto). In an else-if chain it is one statement where an
                      "else" stands before it, and where a branch that stays comes after it, it ends in an
                      if without else whose own statement is closed (braced, or no inner if without else),
                      so that the "else" of that branch belongs to that if; if it starts with "if (INIT;"
                      it is then that one if statement (INIT's scope ends with it). The branches that stay
                      after it are then in the scope of what the heads of that if (and of its else-ifs)
                      declare: a name declared there that one of them uses (also through a macro of the
                      tree) is refused (the chain's own selector aside, in the first head of the
                      replacement when it is that one if and starts with it). In a flat chain where tests
                      stay after it, it is one if without else whose statement ends in break, return or
                      goto on every path, like a branch. Without replacement_placed a function that holds
                      the replacement text already is refused (a forgotten replacement_placed would put
                      the lookup in twice).
  replace_chain       true: the replacement takes the place of the whole chain statement; every branch
                      must be extracted (without a replacement a note says that no code of the function
                      looks up the keys there any more). The init statement of a switch head goes too:
                      "switch (int v = f(); k)" needs a replacement that starts with "if (int v = f();".
  replacement_placed  true (the later batches of one chain): the replacement stands in the chain already, as
                      the branch an earlier job put there; nothing is put in. The tool finds that branch by
                      its tokens and checks the order of the tests against it. For a switch give the lookup
                      as "default: { ... }" in the first batch: a case list would have to grow (a placed
                      lookup without default and without a case label for every key of the batch is
                      refused).
  register            optional. Without it no registration line is written or checked (a note says so).
  register.file, register.function   where the registration lines go: appended to the body of that function,
                      which must stand at file level with a plain name (no Class::f or ns::f: a member of
                      the class or namespace would capture the names), be one function of the file, hold no
                      return, goto or throw (outside lambdas), no macro of the tree (it may hide one) and
                      no "using namespace" or "using enum", be no function-try-block and declare no local
                      named like a handler or a constant key: the lines must run and mean what they say.
                      The registration file must not declare a constant key at file level (or a handler
                      name), nor hold a "using namespace" or "using enum" (a handler file neither).
  register.signature  head of that function if the tool has to create it; register.includes for a new file
  register.line       pattern with KEY and NAME (both required, in the code: not in a comment; NAME not in a
                      literal either): "reg.events.add(\"KEY\", {.update = NAME});"
                      register.line and register.alias must be expression statements (or blocks) that
                      run to their end: no if, loop, label, return, goto, break, continue or throw.
  register.alias      pattern with ALIAS (required) and KEY or NAME or both for every further key of a branch
                      ("reg.events.alias(\"ALIAS\", \"KEY\");", "t.emplace(\"ALIAS\", NAME);"); without it each further key gets a
                      register.line of its own. KEY and ALIAS must be the whole of one plain string
                      literal ("KEY": not raw, prefixed, with more text or glued to another literal) for
                      a string key and stand outside literals for a number or a constant.
  macros_from         directories of the tree whose #defines are read, in every file under them, whatever
                      its name (an included file may be .inc, .def or have no extension) (default: the top
                      directory of source.file); "." is the top of the tree; a directory that does not
                      exist is refused
KEY is the contents of the string literal, or the constant as written.

REFUSALS (apply and verify print all of them and write nothing)
  - a key of an extracted branch appears in another branch (by value), or twice in its own; a key of the
    chain whose comparison the tool cannot work out; an if chain with named constants and literals;
    a register pattern that puts KEY or ALIAS inside quotes for a constant or outside them for a string;
  - source.first_key that matches several chains (add source.index);
  - an extracted branch is not extractable by key: its condition is not pure, a case label is not one
    constant, it shares its body with default, it has an init statement of its own;
  - a branch that stays has a condition that is not pure and stands between the lookup and an extracted
    branch (the order of the tests would change), or between an extracted branch and a branch that stays,
    compares no key and uses the key expression (it may be a lookup an earlier batch placed: it finds the
    new keys too; a final else whose body uses the key expression counts as one); in a series (or the one
    if a series left) without replacement_placed, such a statement in its block (see "series"); with
    replacement_placed: no branch is the replacement;
  - a flat branch or a case that does not end in break, return or goto (it falls through): an extracted
    one always; one that stays if it would run into an extracted branch or into a lookup (the placed one,
    or a branch shaped like one: no key, uses the key expression) (a case: the next one; a flat branch: any
    after it), because it would then run into the lookup or the branch after it, or find the new keys;
  - a case label inside a nested block; a chain that is no statement of a block; a dispatcher in a
    namespace or a class, in an #if block, a template, an overload, or with a "using" (other than a type
    alias) before the chain or a using-directive or using-declaration before it in its file; a pragma that
    may change how code is compiled (also a pragma operator or a macro that expands to one) before it in
    its file, its head included, or in a target file that exists; an attribute or
    a pragma before a label, a block or a statement word; a macro of the tree in source.key or in a job text
    that becomes code; a statement after an else-if chain or a series that holds a macro of the tree or
    cannot be read;
  - in an extracted body: a label; a goto, a "return;" or a break out of the chain without substitution
    (or with a text that holds no statement); a return with a value; "continue" of the dispatcher's loop,
    and in a flat chain a "continue" no loop of the body owns (it leaves the do-while(0) like a break:
    write break);
    static or thread_local; co_return and friends; __func__, __LINE__ and the like; "this"; decltype; any
    macro of the tree (the message names what its body holds when it is one of those, a jump, a label, the
    name of a dispatcher variable, a parameter, a handler or the scratch object); a lambda
    that captures by reference and mentions a dispatcher variable; a preprocessor directive; a comment
    inside a substituted statement; a statement the tool cannot take for one statement (a block after a
    macro: "FOR_EACH(x) { ... }") or that holds a macro of the tree, because the jumps, labels and
    declarations in it would stay unseen; at its top level a statement that may declare a name the body
    takes from the dispatcher and that the tool cannot read;
  - a body that mentions a dispatcher variable the handler cannot get: declared in a statement the tool
    cannot read, static / constexpr / alignas / auto / const / an array / after __pragma, the chain's own
    selector, a variable declared inside the chain statement (in the head of another else-if branch, in the
    head of the chain's own switch, between the cases of a switch), a variable whose type names a type the
    function declares itself ("using T = ...; T obj;": at file level T means something else), the scratch
    object under scratch.instance when the handler has it as another scratch.param, and in mode
    "own" also: a variable of the head of an enclosing statement, a reference, an initialiser that is not
    made of literals (a user-defined literal, 5_tick or "x"_s, is a call), an object of a class (not
    std::string, bbRef, bbVec) with a statement that runs code between the first scratch member and it, or
    a declarator before it in its declaration or after the first member in that one's declaration that
    does (its constructor would run before that code), a
    declaration in another block than the first scratch member (the struct is built once where that one
    stood), a declaration with a goto label between the scratch object and it (a jump back would
    initialise the variable again, the member not), a plain local whose name the struct has as a member
    already (in mode "own" a struct serves one dispatcher); in mode "refs": a variable that is not visible
    where the scratch object already stands (a second chain of one function: give it a struct and an
    object of its own);
  - mode "own" when the dispatcher uses decltype anywhere outside the extracted bodies (its locals become
    references); a scratch object in the dispatcher that is not exactly what the tool writes
    ("STRUCT s;", "STRUCT s{members in the order of the struct};");
  - a body that mentions a parameter name of the signature that is not in handler.params, or a handler's
    name; a body that declares, at its top level, a name it also takes from the dispatcher;
  - a declaration the tool writes in the dispatcher (mode "own": "STRUCT s;" and the binding lines in place
    of the locals; mode "refs": "STRUCT s{...};" before the chain) behind which, in its block, stands a goto
    label that a goto from outside names, or a case / default label of an enclosing switch: the jump
    would skip an initialisation (mode "refs", or braces around the chain, avoids it); a scratch object
    the tool declares whose name the function uses already (also in the body of a macro it uses);
  - a substitution text for a jump that does not return on every path or declares a name at its top level;
    a substitution text with a label or a jump that leaves it early; a substitution text that names
    something a body declares (or may declare) anywhere (it would mean that there), or that names anything
    where the body has a "using namespace" or "using enum" (the names it brings are unknown); a subst.drop of a
    declaration; a "using namespace" or "using enum" among the unbraced statements of a case when that
    case or one after it moves (the cases after it see the names it brings);
  - a replacement that breaks what is around it (see "replacement"); a register pattern that is not
    statements that run to their end; a key expression with a loose operator or, in an if chain, a side
    effect (see "source.key");
  - a registration function that holds return, goto, throw, a macro of the tree or a using-directive, is a
    function-try-block, has a qualified name or declares a name a registration line names;
  - a macro that only one side sees: the source file or the target file of a handler #defines or #undefs a
    name its body or a substitution text uses; the registration file one that a registration line uses;
  - a name that one side sees otherwise: a target file of a handler that declares at file level a name its
    body, a substitution text or the type of a bound variable uses (also as "::name" or "ns::name"); a
    target file that declares an operator function at file level; a registration file that declares a
    constant key at file level, or a source file that does so before the dispatcher; a name a body uses
    that the source file declares at file level before the dispatcher where only it sees it (static,
    const, in an anonymous namespace, a type, an alias; also as "::name" where the dispatcher has a local
    of that name); a "using namespace" or "using enum" in a target file. The names a declaration declares
    include every name of a typedef, the tag and the enumerators of an enum, struct or class defined in
    it ("typedef enum { Red } Col;", "enum E { Red } e;") and the name of a function with a trailing
    return type ("static auto f(int) -> int;"); a name after the "->" of a lambda's trailing return type
    counts as used;
  - a handler name that is not an identifier, is used twice or exists in a target file (handler file,
    registration file, scratch file); a target path that runs through an existing file;
  - an init statement that would be lost, a series whose key a body assigns (or may, through a macro of
    the tree), a parameter by value that a body assigns, a parameter of another built-in type, an array or
    another number of "*", handler.params that names a variable declared inside the chain, a handler
    signature with something after its parameter list or a linkage, a handler with a result that can run
    off its end (see above); a source.includes line after an #include that holds a comment.

SCRATCH
Every variable of the dispatcher that is visible at the chain is known with its type and initialiser:
parameters, locals of the enclosing blocks declared before the chain, variables of enclosing for / if /
while / switch heads (in a for head: the init statement, the range declaration, a declaration in the
condition). The ones a branch of the chain mentions (any branch, extracted or not) and that are not in
handler.params become members, in declaration order, with the same type and the same initialiser. A name is
"mentioned" where it stands free: not after "." "->" "::" (the "->" of a lambda's trailing return type
aside), not before "::", and not in the scope of a declaration of that name inside the body (block
scopes, for / if heads; a scope starts after the whole declarator, so in "char y[sizeof(y)]" the bound
names the outer y; only declarations the tool reads with certainty shadow, so in doubt a name is bound). A local that already reads "T &x = s.x;" is a member
already; its handler binding is the same line. An existing struct is kept and gets the missing members
appended (mode "refs" binds by position: the object's list is the struct's order). A const local is not
carried: a body may use it as a constant, which a reference to a member is not. Mode "own" moves the
construction of all members to the first one's place and their destruction to the end of that block:
initialisers are literals, and an object of another class than std::string, bbRef and bbVec (whose
constructors only hold a value) is refused when a statement that runs code (anything but a declaration of
built-in or those types with literal initialisers) stands between the first member and it; what still
changes is the order among those constructors, and the order of the destructors, which the tool does not
check (a destructor that reads another member or a global sees them later or earlier).

PROOF (verify; apply runs the same code on what it is about to write)
  1. the cut of each extracted branch is exactly head + body + closing brace, the head being the pure
     condition (or the case labels); the chain statement is exactly its branches plus its frame;
  2. NEW source == OLD source with the cuts taken out and the replacement / scratch lines put in, token by
     token, comments included: so nothing else changed in that file;
  3. each handler in NEW == comments of the branch + signature + exactly the expected binding lines + the
     OLD body with the listed substitutions; each binding has the type of the dispatcher's variable;
  4. each target file in NEW, without the handlers, the registration lines and the scratch members, == the
     same file in OLD (a new file: the include lines of the job); the registration lines end the body of
     the registration function; every bound name is a member of the struct with the right type and
     initialiser; the members are those of OLD, in their order, followed by the new ones; handlers and
     struct stand at file level; and each target file is token for token what apply writes, so every piece
     stands where apply puts it (not, say, between a #define and its #undef). The scratch file is compared
     in every batch, also in one that adds no member.
Files the job does not name are not compared (git diff --stat shows them); a handler file the job names
(handler.file, handler.files) that gets no handler must be unchanged.
What the proof does not say: that the replacement (the lookup a person wrote) finds the handler the chain
would have run, that a substitution text means what the jump meant ("return EventFlow::Next;" for a break),
and that the result compiles and calls the same functions (a handler file must see what the body names;
what the source file declares before the dispatcher is refused where only that file sees it and noted
otherwise, but whether the handler file sees the same declaration and no other overload is the build's
and the review's business). The registration lines are checked against the job's pattern, key by key, in
chain order (no "register" in the job: nothing is checked, a note says so); the rest is review, the build
and the regression run.

KNOWN LIMITS
Macros defined outside macros_from are not seen; one defined inside it counts everywhere (the tool does not
follow includes), so a statement holding its name is unreadable in every file. Every file under macros_from
is read for #defines, a data file too (what it seems to define only makes the tool refuse more). A pragma in
a file that the source file or a target file includes is not seen (the tool does not follow includes); nor
is an overload that the handler file sees and the source file does not (a note names every function or
variable of the source file that a body uses). A name is taken for a
constant if the function does not declare it and it is no macro of the tree. The tool does not know the
type of the key: with a char or short key a number key beyond its range compares otherwise in the chain
than in a lookup on int (the build warns for a switch only). A declaration is recognised as "TYPE name ..." (TYPE: built-in words or a qualified name with
template arguments, after attributes and storage words); a reference has an initialiser and a declaration
in a condition too, so "a & b", "a && b" and "if (a * b)" are expressions. A parenthesised declarator
("int (x) = 5;", "int ((x)) = 5;", "int (x)(5);", "int(x);", "std::string(name);") is taken for a declaration
the tool cannot read after a built-in type, a type the dispatcher declares a variable of (const and volatile
aside) or any type with const or volatile behind it ("T const (x) = 5;"), and after any type when "*" or "&"
stands before the parentheses ("Foo *(x) = p;", also when it is a product: "a * (b) = c;"); after any other
name it is read as a call or an element ("Arr(i) = 5;", as the Blitz arrays read), so "Foo(x);" with a class
Foo is not seen as one.
"TYPE *name(...)" and "TYPE &name(...)" are taken for a declaration the tool cannot read (a function that
returns a pointer or reference), also when they are a product or a "&" with a call whose value is thrown
away ("a * f(x);").
A block-scope function declaration ("int helper();", "int twice(int);", "Foo f(Bar b);": empty
parentheses, or a first parameter that starts with a type word or is "Type name") is no variable; "Foo f(a);"
is read as a variable with a direct initialiser. Function pointers, structured
bindings, function declarations, local enums and whatever else starts like a declaration ("TYPE name",
"MACRO(x) name", a declaration word) are "statements the tool cannot read": every name in them outside an
initialiser (after a top-level "=", up to the next top-level ",") and not after ".", "->" or "::" counts as a
variable no handler can get (an enumerator, a base type, a parameter name too: in doubt a name is bound).
An expression statement of that shape whose value is thrown away ("a * b;", "a < b > c;") is read as a
declaration of b or c unless a is a variable the tool knows (the snapshot has no such statement). Types,
typedefs and lambdas that the dispatcher declares locally are not carried (the build shows a body that
needs one). The registration function and the handlers must stand at file level (no namespace block). The
source file cannot be a target file. One job is one chain; a nested chain is a job of its own, before or
after its outer branch moves. In a switch the replacement stands where the first extracted case stood, so a
partial batch needs "default:" or case labels in it. Mode "own": the struct serves one dispatcher. A
statement that is never reached stays unless subst.drop lists it. Layout: bodies keep their indentation, a
comment behind a dropped statement joins the line before it (nothing is ever put on the line of a //
comment); clang-format is the next step anyway. What the tool looks for when it says "assigns" is =, the
compound assignments (and_eq, or_eq, xor_eq too), ++ and --, also on a parenthesised target, and in a series
the assignments in the bodies of the macros of the tree that a branch uses: a call, a reference or another
pointer that changes a variable is not seen.
survey after a batch: the placed lookup is a branch without a key that uses the key expression (in its
condition or its init statement); a note says so instead of a PROBLEM line. survey without KEYEXPR guesses
the key from comparisons with literals only: give KEYEXPR for an if chain on named constants.
apply writes each file under a new temporary name beside it (one no other file has) and then moves it there.

ANALYSE (M32: the rules of docs/ARCHITECTURE.md 7.3 for loop and single-branch dispatchers)
FILE (relative to ROOT) holds the dispatcher FUNCTION. STRUCT is the one definition "struct STRUCT {" in the
files under ROOT/src, and the handlers are all the functions under ROOT/src that take "STRUCT &name". Mode
"own" (every member a value): the dispatcher declares the scratch object "STRUCT s;" at the top level of its
body. Mode "refs" (every member a reference "T &x;"; a struct of both kinds is refused): the dispatcher declares
the locals and, anywhere in its body, the scratch object "STRUCT s{x, y};", whose list must be the members in
their order. A binding line is a statement "T &x = name.x;" of the top level of a body, with T the type of the
member x; a handler must not mention its name anywhere else (refused).
A member is kept if the dispatcher mentions it outside its binding line (mode "own": by its bound name or as
"s.x"; mode "refs": by its name outside the name of its declarator and the list of the scratch object; the
prologue, the loop head, the tail; passing s itself is the call of the hooks, which the report lists). In mode
"refs" it is also kept if its declaration cannot move into the handlers: it is no local of the dispatcher (a
parameter, a variable of a statement head), it is declared static, const, auto, as an array, or its initialiser
may have an effect (only literals after "=", or none for a std::string, bbRef or bbVec, have none).
The dispatcher is a single-branch one if it runs one handler per scratch object: no goto, and every call that
passes s stands in no loop, or in one loop with only ifs and blocks between the two, one of those blocks ending
in break or return, and no continue of that loop (PickItem); two calls stand in the two parts of an if
(Use914). Then every member that is not kept is private: the prologue never writes it and the tail never reads
it, so the handler starts from the same first value. In a loop dispatcher a member that is not kept is private
only if the first free mention of it in each handler that binds it (found as apply finds the mentions it
binds: a variable of that name declared inside the body is another one) is an unconditional write: a statement
"x = ...;" of the top level of the body, or the init statement of a for loop there ("for (x = ...; ...)"),
that mentions x nowhere else. Every other first mention counts as a read: a write inside an if, a loop body, a
switch, a block, a ternary, a short-circuit operand or a lambda; a mention inside a lambda; a compound
assignment, ++ or --; a call that gets x (a non-const reference) or an address of it. A member that no handler
binds and the dispatcher does not use is private too.
The report names the mode and the rule, and gives each member: private, with the handlers that bind it (loop:
that write it first); or kept, with what keeps it: the dispatcher's mention, why its declaration cannot move,
the handlers that may read the value they are given (the first mention that no write precedes on some path,
found by a pass that serves only the report: a branch of an if writes only if the other one writes or leaves
too, a loop body or a case may not run, every mention but the target of a plain "x = ..." statement or for-init
reads; a variable x declared in the body makes its first mention the read), and in a loop dispatcher the
handlers that write it on every path before they read it, but not first at the top level. The last line is
"ANALYSE: n members of STRUCT: p private, k kept (...); nothing written" (exit code 0), with --write "...;
written: FILES", and "; STRUCT removed" when no member is left. A refusal (also a macro of the tree in the
dispatcher or a handler) writes nothing.
--write makes every private member a handler local: its binding line in a handler becomes the declaration of
the member as the struct has it ("int i = 0;"), in mode "refs" as the dispatcher declares the local; its line
in the struct is deleted, and so are its binding line in the dispatcher (mode "own") or its declarator, with
the whole declaration when none is left, and its name in the list of the scratch object (mode "refs"). When no
member is left, the struct goes with the comment lines right above it, and so do the scratch object, its
argument in each hook call ("..., s)") and the parameter "STRUCT &name" of every function and hook type under
src; STRUCT must stand nowhere else. Lines that are deleted must hold nothing else, and a declaration that
loses a declarator must hold no comment. Run clang-format afterwards; tokdiff functions --expect-changed (those
handlers and the dispatcher) proves that nothing else changed.
"""
import argparse
import bisect
import json
import os
import posixpath
import re
import sys
import tempfile
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tokdiff as T  # noqa: E402
from tokdiff import CHAR, COMMENT, DIRECTIVE, IDENT, KEYWORDS, NUMBER, PUNCT, STRING  # noqa: E402

_OPEN, _CLOSE = set('([{'), set(')]}')
_CV = {'const', 'volatile'}
_STORAGE = {'static', 'extern', 'thread_local', 'register', 'constexpr', 'constinit', 'inline', 'mutable'}
_BUILTIN = T._BUILTIN | {'auto'}
_DECLISH = _BUILTIN | _CV | _STORAGE | {'struct', 'class', 'enum', 'union', 'typename', 'decltype', 'typedef', 'using'}
_SPEC_ARG = {'alignas', '__declspec', '__attribute__', '__pragma', '_Pragma'}  # specifiers with an argument in parentheses
_LABELS = ('case', 'default')
_JUMPS = ('break', 'continue', 'return', 'goto')
_STMT_WORDS = set(_LABELS + _JUMPS) | {'if', 'else', 'for', 'while', 'do', 'switch', 'try', 'catch'}
_SPECIFIERS = _STORAGE | {'virtual', 'explicit', 'friend'}
_POSITIONAL = T._POSITIONAL | {'__FUNCTION__', '__func__', '__FUNCSIG__', '__FUNCDNAME__', '__PRETTY_FUNCTION__'}
_COROUTINE = {'co_return', 'co_yield', 'co_await'}
_ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '^=', '&=', '|=', '<<=', '>>=', '++', '--', 'and_eq', 'or_eq', 'xor_eq'}
_LITERAL_INIT = {'-', '+', '{', '}', ',', 'true', 'false', 'nullptr'}


class Refuse(Exception):
    """The job cannot be done as asked (exit code 1). args: the problems, one string each."""


class Usage(Exception):
    pass


def l1(text):
    """A text of the job as the sources are held: bytes seen as Latin-1."""
    return text.encode('utf-8').decode('latin-1')


def frag(text, what='<job>'):
    """The tokens of a piece of text from the job (comments included)."""
    toks, issues = T.lex(text.encode('latin-1'), what)
    if issues:
        raise Usage('%s: %s (in %r)' % (what, issues[0][2], text))
    return toks


def texts(c, lo, hi):
    return [t.text for t in c[lo:hi]]


def show(text, width=70):
    return T._show(text, width)


# ------------------------------------------------------------------------------------------------- files

class Src:
    """One source file: text (Latin-1), toks (all tokens), code (without comments), full (code index ->
    index in toks)."""

    def __init__(self, rel, data):
        self.rel, self.data, self.text = rel, data, data.decode('latin-1')
        self.toks, issues = T.lex(data, rel)
        if issues:
            raise Refuse('%s:%d: %s' % issues[0])
        self.full = [i for i, t in enumerate(self.toks) if t.kind != COMMENT]
        self.code = [self.toks[i] for i in self.full]
        self.eol = '\r\n' if '\r\n' in self.text else '\n'
        self._chunks = self._ci = self._fi = self._lines = None

    def chunks(self):
        if self._chunks is None:
            self._chunks = T.chunk(self.toks, self.rel)
            for c in self._chunks:
                if c.kind == 'unclassified':
                    raise Refuse('%s:%d: the chunker cannot read this file: %s' % (self.rel, c.line, c.note))
        return self._chunks

    def ci(self, tok):
        """Index in code of a token of this file."""
        if self._ci is None:
            self._ci = {t.start: i for i, t in enumerate(self.code)}
        return self._ci[tok.start]

    def fi(self, tok):
        """Index in toks of a token of this file."""
        if self._fi is None:
            self._fi = {t.start: i for i, t in enumerate(self.toks)}
        return self._fi[tok.start]

    def line_of(self, offset):
        if self._lines is None:
            self._lines = [0] + [m.end() for m in re.finditer('\n', self.text)]
        return bisect.bisect_right(self._lines, offset)

    def last_line(self, tok):
        return self.line_of(max(tok.start, tok.end - 1))

    def own_line(self, tok):
        """True if only blanks stand before the token on its line."""
        return not self.text[self.text.rfind('\n', 0, tok.start) + 1:tok.start].strip(' \t')

    def bol(self, tok):
        """Offset of the start of the token's line if only blanks stand before it there, else its own."""
        return self.text.rfind('\n', 0, tok.start) + 1 if self.own_line(tok) else tok.start

    def indent(self, tok):
        return self.text[self.bol(tok):tok.start]


class Tree:
    """The files of a root directory; over: {relative path: bytes} that take the place of files (the
    result apply is about to write)."""

    def __init__(self, root, over=None):
        self.root, self.over, self._src = root, dict(over or {}), {}

    def data(self, rel):
        if rel in self.over:
            return self.over[rel]
        path = os.path.join(self.root, rel)
        if not os.path.isfile(path):
            return None
        with open(path, 'rb') as f:
            return f.read()

    def src(self, rel):
        if rel not in self._src:
            data = self.data(rel)
            self._src[rel] = None if data is None else Src(rel, data)
        return self._src[rel]


# -------------------------------------------------------------------------------------------- statements

class Stmt:
    """A statement as a range [a, b) of code tokens. kind: block, if, for, while, do, switch, try, catch,
    case, default, label, break, continue, return, goto, simple (expression or declaration, with its ";").
    head: the range inside the parentheses of if / for / while / switch / catch / do-while, or the
    expression of a case. kids: the statements inside (if: then and else; block: its statements; a label
    that is the sub-statement of an if, else, loop or switch: the statement it labels; in a block a label
    is a statement of its own, which means the same there). els: index of the "else" of an if. opaque: a
    simple statement the tool cannot read for sure (glued, or it holds a macro of the tree): it may hide
    a label."""
    __slots__ = ('kind', 'a', 'b', 'head', 'kids', 'els', 'opaque')

    def __init__(self, kind, a, b, head=None, kids=None, els=None):
        self.kind, self.a, self.b, self.head, self.kids, self.els, self.opaque = kind, a, b, head, kids or [], els, False


def _where(t):
    return '%s:%d' % (t.file, t.line)


def _close(c, i, hi):
    try:
        return T._close(c, i, hi)
    except T.ChunkError as e:
        raise Refuse(str(e))


def _semi(c, i, hi):
    j = i
    while j < hi:
        t = c[j]
        if t.kind == PUNCT:
            if t.text in _OPEN:
                j = _close(c, j, hi)
            elif t.text == ';':
                return j
            elif t.text in _CLOSE:
                break
        elif t.kind == DIRECTIVE:
            raise Refuse('%s: a preprocessor directive inside a statement' % _where(t))
        j += 1
    raise Refuse('%s: a statement without end' % _where(c[i]))


def parse_items(c, i, hi):
    out = []
    while i < hi:
        st = parse_stmt(c, i, hi)
        out.append(st)
        i = st.b
    return out


def parse_stmt(c, i, hi):
    t = c[i]
    x = t.text

    def paren(j):
        if j >= hi or c[j].text != '(':
            raise Refuse('%s: "(" expected after %s' % (_where(t), x))
        return j, _close(c, j, hi)

    def need(j):
        if j >= hi:
            raise Refuse('%s: a statement is missing after %s' % (_where(t), x))
        return j

    def sub(j):
        """The sub-statement of an if, else, loop, switch, do or try: a label there labels the statement after it."""
        st = parse_stmt(c, need(j), hi)
        if st.kind in ('case', 'default', 'label'):
            kid = sub(st.b)
            st = Stmt(st.kind, st.a, kid.b, st.head, [kid])
        return st

    if t.kind == DIRECTIVE:
        raise Refuse('%s: a preprocessor directive inside a function body' % _where(t))
    if t.kind == PUNCT and x == '{':
        j = _close(c, i, hi)
        return Stmt('block', i, j + 1, kids=parse_items(c, i + 1, j))
    if (t.kind == PUNCT and x == '[' and i + 1 < hi and c[i + 1].text == '[') or x in ('_Pragma', '__pragma'):
        j = i                                           # "[[likely]] case 1:", "[[likely]] { ... }", '_Pragma("...") L: ...'
        while j + 1 < hi and ((c[j].text == '[' and c[j + 1].text == '[') or (c[j].text in ('_Pragma', '__pragma') and c[j + 1].text == '(')):
            j = _close(c, j + (c[j].text != '['), hi) + 1
        if j < hi and (c[j].text == '{' or (c[j].kind == IDENT and (c[j].text in _STMT_WORDS or (
                c[j].text not in KEYWORDS and j + 1 < hi and c[j + 1].text == ':')))):
            what = 'an attribute' if x == '[' else 'a pragma'
            raise Refuse('%s: %s before "%s": the tool reads %s only before a declaration or an expression (take it away)'
                         % (_where(t), what, c[j].text, what))
    if t.kind == IDENT:
        if x == 'if':
            p, q = paren(i + 2 if i + 1 < hi and c[i + 1].text in ('constexpr', 'consteval') else i + 1)
            then = sub(q + 1)
            st = Stmt('if', i, then.b, (p + 1, q), [then])
            if then.b < hi and c[then.b].kind == IDENT and c[then.b].text == 'else':
                els = sub(then.b + 1)
                st.kids.append(els)
                st.els, st.b = then.b, els.b
            return st
        if x in ('for', 'while', 'switch'):
            p, q = paren(i + 1)
            body = sub(q + 1)
            return Stmt(x, i, body.b, (p + 1, q), [body])
        if x == 'do':
            body = sub(i + 1)
            if body.b >= hi or c[body.b].text != 'while':
                raise Refuse('%s: do without while' % _where(t))
            p, q = paren(body.b + 1)
            if q + 1 >= hi or c[q + 1].text != ';':
                raise Refuse('%s: ";" expected after do ... while ( )' % _where(t))
            return Stmt('do', i, q + 2, (p + 1, q), [body])
        if x == 'try':
            kids = [sub(i + 1)]
            j = kids[0].b
            while j < hi and c[j].kind == IDENT and c[j].text == 'catch':
                p, q = paren(j + 1)
                blk = sub(q + 1)
                kids.append(Stmt('catch', j, blk.b, (p + 1, q), [blk]))
                j = blk.b
            return Stmt('try', i, j, kids=kids)
        if x == 'case':
            j, depth, tern = i + 1, 0, 0
            while j < hi:
                y = c[j].text if c[j].kind == PUNCT else ''
                if y in _OPEN:
                    depth += 1
                elif y in _CLOSE:
                    depth -= 1
                elif y == '?' and depth == 0:           # (a "?" in parentheses has its ":" in there too)
                    tern += 1
                elif y == ':' and depth == 0:
                    if not tern:
                        return Stmt('case', i, j + 1, (i + 1, j))
                    tern -= 1
                elif y == ';':
                    break
                j += 1
            raise Refuse('%s: case without ":"' % _where(t))
        if x == 'default' and i + 1 < hi and c[i + 1].text == ':':
            return Stmt('default', i, i + 2)
        if x in _JUMPS:
            return Stmt(x, i, _semi(c, i, hi) + 1)
        if x == 'else':
            raise Refuse('%s: else without if' % _where(t))
        if x not in KEYWORDS and i + 1 < hi and c[i + 1].kind == PUNCT and c[i + 1].text == ':':
            return Stmt('label', i, i + 2)
    st = Stmt('simple', i, _semi(c, i, hi) + 1)
    st.opaque = bool(_glued(c, st.a, st.b))
    return st


def _leaves(st):
    """True if control never runs past the statement: a jump, a block whose statements end in one, an
    if / else whose two parts both leave."""
    if st.kind in _JUMPS:
        return True
    if st.kind == 'block':
        return _leaves_seq(st.kids)
    return st.kind == 'if' and len(st.kids) == 2 and all(_leaves(k) for k in st.kids)


def _leaves_seq(items):
    """True if control never runs off the end of the statements (what follows a jump is not reached, unless
    a label stands there or in it: a goto or a case can enter there)."""
    out = False
    for st in items:
        if st.kind in ('case', 'default', 'label'):
            out = False
        elif not out or _has_label(st):
            out = _leaves(st)
    return out


def _returns(items):
    """True if every path through the statements ends in a return (what a substitution text for a jump must
    do: break, continue, goto and an empty statement do not leave the handler)."""
    def one(st):
        if st.kind == 'return':
            return True
        if st.kind == 'block':
            return _returns(st.kids)
        return st.kind == 'if' and len(st.kids) == 2 and all(one(k) for k in st.kids)
    out = False
    for st in items:
        if st.kind in ('case', 'default', 'label'):
            out = False
        elif not out or _has_label(st):
            out = one(st)
    return out


def _has_label(st):
    """True if the statement is or holds a label, or may hide one (an opaque statement)."""
    return st.kind in ('case', 'default', 'label') or st.opaque or any(_has_label(k) for k in st.kids)


def _stray(items, brk=False, cont=False, sw=False):
    """The statements of a job text that act outside it: a break or continue that no loop or switch of the
    text owns, a goto, a goto label, a case or default label that is no label of a switch of the text."""
    out = []
    for st in items:
        k = st.kind
        if k in ('goto', 'label') or (k in _LABELS and not sw) or (k == 'break' and not brk) or (k == 'continue' and not cont):
            out.append(st)
        loop = k in ('for', 'while', 'do')
        for kid in st.kids:
            if k == 'switch':
                out += _stray(kid.kids if kid.kind == 'block' else [kid], True, cont, kid.kind == 'block')
            else:
                out += _stray([kid], brk or loop, cont or loop)
    return out


def _lambdas(c, lo, hi):
    """The lambdas in c[lo:hi]: (index of the "[", of its "]", of the "{" and of the "}" of the body). A "["
    that does not follow a value starts one if "{" comes after "]", "(...)" and words like mutable."""
    out = []
    for i in range(lo, hi):
        t, p = c[i], c[i - 1]
        if t.kind != PUNCT or t.text != '[' or c[i + 1].text == '[' or p.text == '[' or p.kind in (NUMBER, STRING, CHAR) \
                or p.text in (')', ']') or (p.kind == IDENT and p.text not in KEYWORDS):
            continue
        j = _close(c, i, hi)
        e = _close(c, j + 1, hi) + 1 if j + 1 < hi and c[j + 1].text == '(' else j + 1
        while e < hi and c[e].text not in ('{', '}', ')', ']', ';', ','):
            e = _close(c, e, hi) + 1 if c[e].text in ('(', '[') else e + 1
        if e < hi and c[e].text == '{':
            out.append((i, j, e, _close(c, e, hi)))
    return out


def _glued(c, a, b):
    """Why the simple statement c[a:b] is more than the one expression or declaration it was taken for, ''
    if it is not. "MACRO(x) { ...; }", "[[likely]] { ...; }" and a macro without ";" before a statement
    read like that: the block's statements, jumps and declarations would stay unseen."""
    bodies = [(o, e) for _, _, o, e in _lambdas(c, a, b)]
    stack = []
    for i in range(a, b - 1):
        t = c[i]
        if any(o < i < e for o, e in bodies):
            continue
        if t.kind == IDENT and t.text in _STMT_WORDS:
            return 'it holds "%s", so it is more than one statement (a macro or an attribute before it?)' % t.text
        if t.kind != PUNCT:
            continue
        if t.text in _OPEN:
            stack.append(t.text)
        elif t.text in _CLOSE:
            stack.pop()
            if t.text == '}' and not stack and i + 1 < b - 1 and (
                    c[i + 1].kind in (IDENT, NUMBER, STRING, CHAR) or c[i + 1].text == '{'):
                return 'something follows its "}" that is a statement of its own'
        elif t.text == ';' and stack and stack[-1] == '{':
            return 'it holds a block of statements (after a macro or an attribute?)'
    return ''


# ------------------------------------------------------------------------------------------ declarations

class Decl:
    """A variable declaration: specs (storage words), the type [tlo, thi), ds (the declarators), ok (False:
    something after a declarator that the tool cannot read), colon (index of the ":" of a range-for), next
    (parameters: index after the ",")."""
    __slots__ = ('specs', 'tlo', 'thi', 'ds', 'ok', 'colon', 'next')


class D:
    """A declarator: [lo, hi); ops ("*", "&", "const" before the name) = [lo, name); name (index, None for
    an unnamed parameter); suffix (array brackets) = [name + 1, sfx); init (range or None), ikind ("=", "{",
    "(" or "")."""
    __slots__ = ('lo', 'name', 'sfx', 'init', 'ikind', 'hi')


def _angle(c, j, hi):
    """c[j] is "<": the index after the ">" that closes a template argument list, or None. The arguments
    may be anything ("int(int)", "N + 1", "(a > b)"): brackets are skipped, a ";" ends the search."""
    depth = 0
    while j < hi:
        x = c[j].text if c[j].kind == PUNCT else ''
        if x == '<':
            depth += 1
        elif x == '>':
            depth -= 1
        elif x == '>>':
            depth -= 2
        elif x in _OPEN:
            j = _close(c, j, hi)
        elif x == ';' or x in _CLOSE:
            return None
        j += 1
        if depth <= 0:
            return j if depth == 0 else None
    return None


def _attrs(c, i, hi):
    """The index after the attributes "[[...]]" that start at i."""
    while i + 1 < hi and c[i].kind == PUNCT and c[i].text == '[' and c[i + 1].text == '[':
        i = _close(c, i, hi) + 1
    return i


def _top(c, lo, hi, marks):
    """The index of the first token of marks in c[lo:hi] that stands outside every bracket, or hi."""
    depth = 0
    for j in range(lo, hi):
        if c[j].kind == PUNCT:
            x = c[j].text
            if depth == 0 and x in marks:
                return j
            depth += (x in _OPEN) - (x in _CLOSE)
    return hi


def _type(c, i, hi):
    """Index after the type that starts at i, or None: built-in words, or [::]name[<...>]{::name[<...>]},
    with const / volatile around it and struct / class / enum / typename before it."""
    j = i
    while j < hi and c[j].text in _CV:
        j += 1
    if j < hi and c[j].text in ('struct', 'class', 'enum', 'union', 'typename'):
        j += 1
    if j >= hi:
        return None
    if c[j].text in _BUILTIN:
        while j < hi and (c[j].text in _BUILTIN or c[j].text in _CV):
            j += 1
        return j
    if c[j].text == '::':
        j += 1
    while True:
        if j >= hi or c[j].kind != IDENT or c[j].text in KEYWORDS:
            return None
        j += 1
        if j < hi and c[j].text == '<':
            j = _angle(c, j, hi)
            if j is None:
                return None
        if j + 1 < hi and c[j].text == '::':
            j += 1 + (c[j + 1].text == 'template')      # ("Foo::template Bar<int> x")
            continue
        break
    while j < hi and c[j].text in _CV:
        j += 1
    return j


def _params(c, lo, hi):
    """True if c[lo:hi], the inside of "T name(...)", is surely a parameter list (so the declaration is one of
    a function): empty, or its first part starts with a built-in type word, const, volatile, struct ...
    (not a cast "int(3)") or is "Type name". "Foo f(a)" stays a variable: a may be one."""
    if lo >= hi:
        return True
    a, b = _split(c, lo, hi, ',')[0]
    j = _attrs(c, a, b)
    if j < b and c[j].text in _CV | {'struct', 'class', 'enum', 'union', 'typename'}:
        return True
    if j < b and c[j].text in _BUILTIN:
        k = _type(c, j, b)
        return k is None or k >= b or c[k].text not in ('(', '{')
    k = _type(c, j, b)
    return k is not None and k < b and c[k].kind == IDENT and c[k].text not in KEYWORDS


def parse_decl(c, lo, hi, colon=False, one=False, refs=False):
    """c[lo:hi] (without ";") as a variable declaration -> Decl, or None if it is none. colon: a range-for
    head ("T x : list"). one: a parameter: one declarator, the name may be missing, ends at a ",". refs: a
    reference may stand without initialiser (a member). Elsewhere "a & b" and "a && b" are expressions."""
    i = _attrs(c, lo, hi)
    d = Decl()
    d.specs, d.ds, d.ok, d.colon, d.next = [], [], True, None, None
    while i < hi and (c[i].text in _STORAGE or c[i].text in _SPEC_ARG):
        d.specs.append(c[i].text)
        i += 1
        if c[i - 1].text in _SPEC_ARG and i < hi and c[i].text == '(':
            i = _close(c, i, hi) + 1
        i = _attrs(c, i, hi)
    d.tlo = i
    i = _type(c, i, hi)
    if i is None:
        return None
    d.thi = i
    while True:
        dd = D()
        dd.lo = i
        while i < hi and c[i].text in ('*', '&', '&&', 'const', 'volatile'):
            i += 1
        ref = any(t.text in ('&', '&&') for t in c[dd.lo:i])
        if i < hi and c[i].kind == IDENT and c[i].text not in KEYWORDS:
            dd.name = i
            i += 1
        elif one and (i >= hi or c[i].text in (',', '=')):
            dd.name = None
        elif d.ds:
            d.ok = False
            return d
        else:
            return None
        while i < hi and c[i].text == '[':
            i = _close(c, i, hi) + 1
        dd.sfx, dd.init, dd.ikind = i, None, ''
        if i < hi and c[i].text == '=':
            e, depth = i + 1, 0
            while e < hi and not (depth == 0 and c[e].text == ',' and c[e].kind == PUNCT):
                if c[e].kind == PUNCT:
                    depth += (c[e].text in _OPEN) - (c[e].text in _CLOSE)
                e += 1
            dd.init, dd.ikind, i = (i + 1, e), '=', e
        elif i < hi and c[i].kind == PUNCT and c[i].text in ('{', '(') and dd.name is not None:
            e = _close(c, i, hi) + 1
            if c[i].text == '(' and not one and _params(c, i + 1, e - 1):
                if not d.ds:                            # "int helper();", "int twice(int);": a function, no variable
                    return None
                d.ok = False
                return d
            dd.init, dd.ikind, i = (i, e), c[i].text, e
        dd.hi = i
        if ref and dd.init is None and not (one or refs or (colon and i < hi and c[i].text == ':')):
            if not d.ds:
                return None                             # "a & b", "a && b": a reference has an initialiser
            d.ok = False
            return d
        d.ds.append(dd)
        if i >= hi:
            return d
        if c[i].text == ',' and c[i].kind == PUNCT:
            if one:
                d.next = i + 1
                return d
            i += 1
            continue
        if colon and c[i].text == ':' and len(d.ds) == 1 and dd.init is None:
            d.colon = i
            return d
        if len(d.ds) == 1 and dd.init is None:
            return None                                 # "a * b + c", "Foo bar baz": not a declaration
        d.ok = False
        return d


def _split(c, lo, hi, sep):
    """The ranges of c[lo:hi] between the separators that stand outside every bracket."""
    parts, depth, a = [], 0, lo
    for j in range(lo, hi):
        if c[j].kind == PUNCT:
            x = c[j].text
            if x in _OPEN:
                depth += 1
            elif x in _CLOSE:
                depth -= 1
            elif x == sep and depth == 0:
                parts.append((a, j))
                a = j + 1
    parts.append((a, hi))
    return parts


def _strip(c, lo, hi):
    while hi - lo >= 2 and c[lo].text == '(' and c[lo].kind == PUNCT and _close(c, lo, hi) == hi - 1:
        lo, hi = lo + 1, hi - 1
    return lo, hi


def _bare(typ):
    """Type texts without const and volatile."""
    return tuple(x for x in typ if x not in _CV)


def _maybe_decl(c, lo, hi, types=()):
    """c[lo:hi] is nothing parse_decl reads. True if it may be a declaration all the same: it starts with
    a declaration word (structured binding, typedef, using, a local type), with two names in a row, it
    looks like a function pointer or a function that returns a pointer or reference ("Foo *f(long)"), or it
    is a parenthesised declarator (the parentheses may nest) after a built-in type, a type of types (token
    texts; const and volatile do not count) or any type with const or volatile after it: "int (x) = 5",
    "int ((x))", "int (x)(5)", "T const (x) = 5", "std::string(name)", or after any type with "*" or "&"
    before the parentheses: "Foo *(x) = p". "int(a) & b" (a cast) and everything else is an expression; so is "Foo(x) = 1"
    for a Foo the tool does not know as a type (a Blitz array reads so)."""
    i = _attrs(c, lo, hi)
    if i >= hi:
        return False
    x = c[i].text
    j = _type(c, i, hi)
    if j is not None and j < hi:                        # "int ((x)) = 5", "Foo *(cur) = p", "int (*p) = q": a name in parentheses
        m, opened = j, 0
        while m < hi and c[m].text in ('*', '&', '&&', 'const', 'volatile', '('):
            opened += c[m].text == '('
            m += 1
        k = m + 1
        while opened and k < hi and c[k].text == ')':
            opened, k = opened - 1, k + 1
        if (c[j].text in ('(', '*', '&', '&&') and m < hi and c[m].kind == IDENT and c[m].text not in KEYWORDS and k > m + 1
                and not opened and (k >= hi or c[k].text in ('=', '{', '[', ',', '('))
                and (c[j].text != '(' or x in _BUILTIN or c[j - 1].text in _CV or _bare(texts(c, i, j)) in {_bare(t) for t in types})):
            return True                                 # (no expression has "const" after a name; "a * (b) = c" is none)
    if x in _BUILTIN and i + 1 < hi and c[i + 1].text == '(' and not (i + 2 < hi and c[i + 2].text in ('*', '&', '&&')):
        return False
    if x in _DECLISH or x in _SPEC_ARG or x == 'namespace':
        return True
    j = _type(c, i, hi)
    if j is None or j >= hi:
        return False
    if c[j].kind == IDENT and c[j].text not in KEYWORDS:
        return True
    m = j                                               # "Foo *pick(long)", "Foo &f(int)", "Foo *(*fp)(int)"
    while m < hi and c[m].text in ('*', '&', '&&', 'const', 'volatile'):
        m += 1
    if m > j and m + 1 < hi and ((c[m].kind == IDENT and c[m].text not in KEYWORDS and c[m + 1].text == '(')
                                 or (c[m].text == '(' and c[m + 1].text in ('*', '&', '&&'))):
        return True
    if c[j].kind == PUNCT and c[j].text == '(':         # "MACRO(int) v", "Foo (*fp)(int)", "TYPE(int) *v"
        k = _close(c, j, hi)
        return k + 1 < hi and ((c[k + 1].kind == IDENT and (c[k + 1].text not in KEYWORDS or c[k + 1].text in _DECLISH)) or (
            c[j + 1].text in ('*', '&', '&&') and c[k + 1].text in ('(', '[')) or (
            k > j + 1 and all(y.text in _BUILTIN or y.text in _CV or y.text in ('*', '&') for y in c[j + 1:k])))
    return False


def _expand(names, macros):
    """The names with the identifiers in the bodies of the macros among them, followed through the macros."""
    out, todo = set(names), [n for n in names if n in macros]
    while todo:
        for x in macros[todo.pop()]:
            if x not in out and re.match(r'[A-Za-z_]\w*$', x) and x not in KEYWORDS:
                out.add(x)
                if x in macros:
                    todo.append(x)
    return out


def _reach(names, macros):
    """Every token text of the bodies of the macros among the names, followed through the macros they use."""
    return {x for m in _expand(names, macros) if m in macros for x in macros[m]}


def _declarable(c, lo, hi, how='stmt', macros=(), inits=False):
    """The names that c[lo:hi], a declaration the tool cannot read, may declare: every name in it (inits: not
    those of an initialiser, what follows a "=" outside brackets up to the next "," there; in a range-for not
    its range, after the ":"), so also the enumerators of "enum E : int { A = 1 }", the "p" of "struct L : B
    {} *p" and the "b" of "int (a) = 1, b = 2"; not a name written after ".", "->" or "::" or before "::"
    (but every name of a "using" declaration); and the names in the bodies of the macros it holds (also in
    an initialiser: "int a = START;" with "#define START 0; int b = 7")."""
    if how == 'range':
        hi = _top(c, lo, hi, (':',))
    qual = c[_attrs(c, lo, hi)].text != 'using' if lo < hi else True
    out, skip, depth = {t.text for t in c[lo:hi] if t.kind == IDENT and t.text in macros}, False, 0
    for j in range(lo, hi):
        t = c[j]
        if t.kind == PUNCT:
            if inits and depth == 0 and t.text in ('=', ','):
                skip = t.text == '='
            depth += (t.text in _OPEN) - (t.text in _CLOSE)
        elif t.kind == IDENT and t.text not in KEYWORDS and not skip and not (qual and (
                (j > lo and c[j - 1].text in ('.', '->', '::')) or (j + 1 < hi and c[j + 1].text == '::'))):
            out.add(t.text)
    return _expand(out, macros)


def read_decl(c, lo, hi, how='stmt', types=(), macros=()):
    """c[lo:hi] (without ";") -> (Decl, None) for a declaration the tool reads; (None, names) for one it may
    be but cannot read: the names it may declare (_declarable); (None, None) for an expression. how: 'stmt'
    (a statement, the init part of a head), 'cond' (the condition of if / while / for / switch: a
    declaration there has an initialiser, so "a * b" is none), 'range' (the declaration of a range-for),
    'catch', 'expr' (no declaration possible). A macro of the tree (macros) anywhere in it makes it one the
    tool cannot read: "UNUSED x;", "TYPE(int) *p = q;", "int a = START;" (START may end the declaration and
    start another)."""
    if how == 'expr' or lo >= hi:
        return None, None
    if how == 'cond' and _top(c, lo, hi, ('=', '{')) == hi:
        return None, None
    if macros and any(t.kind == IDENT and t.text in macros for t in c[lo:hi]):
        return None, _declarable(c, lo, hi, how, macros, True)
    d = parse_decl(c, lo, hi, colon=how == 'range', one=how == 'catch')
    if d is not None and d.ok:
        if (how == 'cond' and d.ds[0].init is None) or (how == 'range' and d.colon is None):
            return None, None
        return d, None
    if d is not None:                                   # (something after a declarator it cannot read: every name)
        return None, _declarable(c, lo, hi, how, macros)
    return (None, _declarable(c, lo, hi, how, macros, True)) if _maybe_decl(c, lo, hi, types) else (None, None)


def head_parts(c, st):
    """The parts of the head of an if / for / while / switch / catch statement, for read_decl:
    [(lo, hi, how)]."""
    lo, hi = st.head
    if st.kind == 'catch':
        return [(lo, hi, 'catch')]
    if st.kind not in ('if', 'for', 'while', 'switch'):
        return [(lo, hi, 'expr')]
    parts = _split(c, lo, hi, ';')
    if st.kind == 'for':                                # "for (decl : r)", "for (init; decl : r)", "for (init; cond; e)"
        return ([parts[0] + ('range',)] if len(parts) == 1 else [parts[0] + ('stmt',), parts[1] + ('range',)] if len(parts) == 2
                else [parts[0] + ('stmt',), parts[1] + ('cond',)] + [p + ('expr',) for p in parts[2:]])
    return [p + ('stmt',) for p in parts[:-1]] + [parts[-1] + ('cond',)]


# ------------------------------------------------------------------------------------ function and names

class Local:
    """A variable of the dispatcher that is visible at the chain. kind: param, plain (a local of an
    enclosing block), bound (a local "T &x = s.x;" whose s is the scratch object at the chain; via: the
    Local of that s), head (declared in the head of an enclosing statement),
    init (the chain's own selector), inner (declared inside the chain statement: in the head of an else-if
    branch or between the cases of a switch), unparsed (a name in a declaration the tool cannot read).
    type / ops / init: token texts; ttext / itext: as written; why: why no struct can carry it ('' if one
    can); st, d, k: its statement, Decl and declarator number; block: the block statement it is declared
    in; owner: the number of the branch that declares an inner one."""
    __slots__ = ('name', 'kind', 'type', 'ops', 'init', 'ikind', 'ttext', 'itext', 'why', 'line', 'st', 'd',
                 'k', 'block', 'order', 'owner', 'via')


class Fn:
    """A function definition of a file: c (the code tokens of the file), [plo, phi) the parameters,
    lo / hi the braces of the body, stmts, block (the body as a Stmt), chunk (the chunker's record),
    macros (the macros of the tree: a simple statement that holds one is opaque)."""

    def __init__(self, src, name, macros=()):
        def match(k):
            return k.kind == 'function' and (k.name == name or k.name.endswith('::' + name))
        found = [k for k in src.chunks() if match(k)]
        hidden = [k for k in _within(src.chunks()) if match(k)] if not found else []
        if hidden:
            raise Refuse('%s:%d: the function %s stands inside a preprocessor conditional block (#if, #ifdef ...), which the '
                         'tool does not take' % (src.rel, hidden[0].line, name))
        if len(found) != 1:
            raise Refuse('%s: %s' % (src.rel, 'no function %s' % name if not found else '%d functions %s (lines %s): %s' % (
                len(found), name, ', '.join(str(k.line) for k in found), 'overloads, which the tool cannot tell apart (rename '
                'one first)' if len({k.name for k in found}) == 1 else 'give the qualified name')))
        k = found[0]
        base = src.ci(k.tokens[0])
        self.src, self.name, self.c, self.a, self.chunk, self.macros = src, k.name, src.code, base, k, macros
        self.plo, self.phi = base + k.params[0] + 1, base + k.params[1] - 1
        self.lo, self.hi = base + k.body[0], base + k.body[1] - 1
        self.stmts = parse_items(self.c, self.lo + 1, self.hi)
        self.block = Stmt('block', self.lo, self.hi + 1, kids=self.stmts)
        self._declared = None

        def mark(items):                                # ("CASE(1) x = 1;" may hide a label)
            for st in items:
                if st.kind == 'simple' and any(t.kind == IDENT and t.text in macros for t in self.c[st.a:st.b]):
                    st.opaque = True
                mark(st.kids)
        if macros:
            mark(self.stmts)

    def declared(self):
        """Every name the function declares or may declare, anywhere (parameters, locals, heads): none of
        them is a named constant. At least what scope() takes for a variable: a parameter it cannot read
        gives every name from there on, and a local is read with the types of every variable of the
        function ("I (x) = 5;" after "I base;")."""
        if self._declared is None:
            c, out, types = self.c, set(), set()

            def take(lo, hi, how):
                d, cut = read_decl(c, lo, hi, how, types, self.macros)
                if d is not None:
                    out.update(c[dd.name].text for dd in d.ds if dd.name is not None)
                    types.add(tuple(texts(c, d.tlo, d.thi)))
                elif cut is not None:
                    out.update(cut)

            def walk(items):
                for st in items:
                    if st.kind == 'simple':
                        if _glued(c, st.a, st.b):
                            out.update(_declarable(c, st.a, st.b, 'stmt', self.macros))
                        else:
                            take(st.a, st.b - 1, 'stmt')
                    elif st.head and st.kind != 'case':
                        for a, e, how in head_parts(c, st):
                            take(a, e, how)
                    walk(st.kids)
            i = self.plo
            while i < self.phi:
                d = parse_decl(c, i, self.phi, one=True)
                if d is None or not d.ok:
                    out.update(_declarable(c, i, self.phi, 'stmt', self.macros))
                    break
                out.update(c[dd.name].text for dd in d.ds if dd.name is not None)
                types.add(tuple(texts(c, d.tlo, d.thi)))
                i = d.next or self.phi
            walk(self.stmts)                            # (twice: a type known only from a later declaration counts too)
            walk(self.stmts)
            self._declared = out
        return self._declared

    def labels(self):
        """The code indices of the goto labels of the function."""
        out = []

        def walk(items):
            for st in items:
                if st.kind == 'label':
                    out.append(st.a)
                walk(st.kids)
        walk(self.stmts)
        return out


def _within(chunks):
    """The chunks and the chunks inside their conditional blocks."""
    for k in chunks:
        yield k
        yield from _within(k.inner)


def _using_dir(k):
    """True for a chunk "using namespace X;" or "using enum E;": it brings names nobody spells."""
    return k.kind == 'using_directive' or (k.kind == 'using' and len(k.tokens) > 1 and k.tokens[1].text == 'enum')


def _decl_names(k):
    """(the types it defines, every name) that the file-level chunk k declares: the chunker's names, completed
    where they fall short. A type defined in a typedef or a variable declaration gives its tag and its
    enumerators (names only its file sees, whatever the linkage of the variable), a typedef every declarator
    ("typedef long I1, *PI1;"), a function with a trailing return type its own name ("auto f(int) -> int;")."""
    toks = [t for t in k.tokens if t.kind != COMMENT]
    names, types = set(k.names), set()
    if k.kind in ('prototype', 'function') and k.params and any(
            t.text == '->' for t in k.tokens[k.params[1]:k.body[0] if k.body else len(k.tokens)]):
        names = {next((t.text for t in reversed(k.tokens[:k.params[0]]) if t.kind == IDENT and t.text not in KEYWORDS), '')} - {''}
    if k.kind in ('typedef', 'variable'):
        depth = 0
        for j, t in enumerate(toks):
            if t.kind == PUNCT and t.text == '{' and depth == 0:       # a class body: its tag before it, its enumerators in it
                key = max((n for n in range(j) if toks[n].text in ('struct', 'class', 'union', 'enum')), default=None)
                head = toks[key + 1:j] if key is not None else []
                head = head[:next((n for n, x in enumerate(head) if x.text == ':'), len(head))]
                if key is not None and all(x.kind == IDENT or x.text == '::' for x in head):
                    types |= {x.text for x in head if x.kind == IDENT and x.text not in KEYWORDS}
                    if 'enum' in (toks[key].text, toks[key - 1].text if key else ''):
                        types |= set(T._enumerators(toks, (j, _close(toks, j, len(toks)) + 1)))
            if t.kind == PUNCT:
                depth += (t.text in _OPEN) - (t.text in _CLOSE)
            elif (k.kind == 'typedef' and depth == 0 and t.kind == IDENT and t.text not in KEYWORDS and j + 1 < len(toks)
                  and toks[j + 1].text in (',', ';', '[')):
                names.add(t.text)                       # (a declarator of the typedef)
    return types, names | types


_PRAGMA_OK = {'once', 'warning', 'region', 'endregion', 'comment', 'message'}


def _pragmas(toks, macros=()):
    """The pragmas among the tokens that may change how code is compiled or what it means (float_control,
    fp_contract, fenv_access, optimize, push_macro ...: every one but those of _PRAGMA_OK), written "#pragma",
    "__pragma(...)" or '_Pragma("...")', or a macro of the tree (macros) whose body, followed through the macros,
    holds a pragma operator (which pragma the tool cannot tell) -> [(line, text)]."""
    out = []
    for n, t in enumerate(toks):
        if t.kind == DIRECTIVE and T.directive_name(t) == 'pragma':
            word = t.sub[2].text if len(t.sub) > 2 else ''
        elif t.kind == IDENT and t.text in ('__pragma', '_Pragma') and n + 2 < len(toks) and toks[n + 1].text == '(':
            x = toks[n + 2]
            word = re.match(r'[^"]*"\s*(\w*)', x.text).group(1) if x.kind == STRING else x.text
        elif t.kind == IDENT and t.text in macros and _reach({t.text}, macros) & {'__pragma', '_Pragma'}:
            out.append((t.line, 'the macro %s, which expands to a pragma operator,' % t.text))
            continue
        else:
            continue
        if word not in _PRAGMA_OK:
            out.append((t.line, show(t.text if t.kind == DIRECTIVE else ' '.join(y.text for y in toks[n:n + 3]), 50)))
    return out


def _unparsed(names, line, out):
    """Every one of the names becomes a variable that a statement the tool cannot read (at line) may declare."""
    for n in sorted(names):
        loc = Local()
        loc.name, loc.kind, loc.line, loc.why = n, 'unparsed', line, 'declared in a statement the tool cannot read'
        loc.type = loc.ops = ()
        loc.init = loc.st = loc.d = loc.block = loc.owner = loc.via = None
        out.pop(n, None)
        loc.order = len(out)
        out[n] = loc


def _take(fn, d, kind, st, block, inst, out):
    """Adds the variables of the declaration d (a Decl that is ok) to out."""
    c, text = fn.c, fn.src.text
    for k, dd in enumerate(d.ds):
        if dd.name is None:
            continue
        loc = Local()
        loc.name, loc.kind, loc.line = c[dd.name].text, kind, c[dd.name].line
        loc.type, loc.ttext = tuple(texts(c, d.tlo, d.thi)), text[c[d.tlo].start:c[d.thi - 1].end]
        loc.ops = tuple(texts(c, dd.lo, dd.name))
        loc.init = tuple(texts(c, *dd.init)) if dd.init else None
        loc.itext = text[c[dd.init[0]].start:c[dd.init[1] - 1].end] if dd.init and dd.init[0] < dd.init[1] else ''
        loc.ikind, loc.st, loc.d, loc.k, loc.block, loc.owner, loc.via = dd.ikind, st, d, k, block, None, None
        const = kind != 'param' and (loc.ops[-1:] == ('const',) or ('const' in loc.type and not {'*', '&', '&&'} & set(loc.ops)))
        loc.why = ('declared ' + ' '.join(d.specs) if d.specs else 'declared auto' if 'auto' in loc.type
                   else 'an array' if dd.sfx != dd.name + 1 else 'declared with "&&"' if '&&' in loc.ops
                   else 'declared const (a body may use it as a constant, which a reference to a member is not)' if const else '')
        if kind == 'plain' and loc.ops[-1:] == ('&',) and inst and loc.init == (inst, '.', loc.name) and dd.ikind == '=' and inst in out:
            loc.kind, loc.via = 'bound', out[inst]      # (scope() checks that this "s" is the scratch object at the chain)
        loc.order = len(out)
        out.pop(loc.name, None)
        out[loc.name] = loc


def scope(fn, pos, inst=None):
    """What is visible at the code index pos (the first token of a chain) -> ({name: Local} in declaration
    order, the enclosing for / while / do / switch statements, outermost first, what stands before pos
    that no handler at file level could have: messages)."""
    c, names, loops, bad = fn.c, {}, [], []
    i = fn.plo
    while i < fn.phi:
        d = parse_decl(c, i, fn.phi, one=True)
        if d is None or not d.ok:
            _unparsed(_declarable(c, i, fn.phi, 'stmt', fn.macros), c[i].line, names)
            break
        e = d.next - 1 if d.next else fn.phi
        if texts(c, i, e) != ['void']:
            _take(fn, d, 'param', None, None, inst, names)
        i = d.next or fn.phi

    def take(lo, hi, how, kind, st, block):
        d, cut = read_decl(c, lo, hi, how, {l.type for l in names.values() if l.type}, fn.macros)
        if d is not None:
            _take(fn, d, kind, st, block, inst, names)
        elif cut is not None:
            _unparsed(cut, c[lo].line, names)

    def down(items, block):
        for st in items:
            if st.b <= pos:
                if st.kind == 'simple':                 # (only "using T = ...;" names nothing it does not spell)
                    if c[st.a].text == 'namespace' or (c[st.a].text == 'using' and texts(c, st.a + 2, st.a + 3) != ['=']):
                        bad.append('%s: "%s" stands before the chain: a handler at file level would not see those names'
                                   % (_where(c[st.a]), show(' '.join(texts(c, st.a, st.b)), 50)))
                    elif _glued(c, st.a, st.b):
                        _unparsed(_declarable(c, st.a, st.b, 'stmt', fn.macros), c[st.a].line, names)
                    else:
                        take(st.a, st.b - 1, 'stmt', 'plain', st, block)
                continue
            if st.a >= pos:
                return
            if st.kind == 'block':
                down(st.kids, st)
            else:
                if st.head and st.kind in ('if', 'for', 'while', 'switch', 'catch'):
                    for a, e, how in head_parts(c, st):
                        take(a, e, how, 'head', st, None)
                if st.kind in ('for', 'while', 'do', 'switch'):
                    loops.append(st)
                for kid in st.kids:
                    if kid.a <= pos < kid.b:
                        down([kid], None)
            return
    down(fn.stmts, fn.block)
    for loc in names.values():                          # "T &x = s.x;" with another "s" than the one at pos is a plain reference
        if loc.kind == 'bound' and loc.via is not names.get(inst):
            loc.kind = 'plain'
    return names, loops, bad


def block_at(fn, pos):
    """The block statement of which the statement that starts at the code index pos is an item, or None."""
    st = fn.block
    while True:
        for k in st.kids:
            if k.a == pos and st.kind == 'block':
                return st
            if k.a <= pos < k.b:
                st = k
                break
        else:
            return None


def skipped(fn, block, at):
    """The labels a jump can reach past the statement that starts at at, in the block statement block:
    -> [(line, label text)]. A goto label behind it that a goto from outside [at, end of block) names, and
    a case / default label behind it of a switch that encloses the block. A declaration with an
    initialiser there would not compile ("initialization skipped by label")."""
    c, gotos, out = fn.c, defaultdict(list), []

    def collect(items):
        for st in items:
            if st.kind == 'goto':
                gotos[c[st.a + 1].text].append(st.a)
            collect(st.kids)
    collect(fn.stmts)

    def walk(items, outer):
        for st in items:
            if st.a > at and st.kind == 'label' and any(not at <= g < block.b for g in gotos[c[st.a].text]):
                out.append((c[st.a].line, c[st.a].text + ':'))
            elif st.a > at and st.kind in _LABELS and outer:
                out.append((c[st.a].line, ' '.join(texts(c, st.a, st.b))))
            walk(st.kids, outer and st.kind != 'switch')
    walk(block.kids, True)
    return out


def chain_scope(fn, ch, inst=None):
    """scope() at the chain, plus what the chain statement itself declares for its branches: the selector
    (the init statement of the first branch of an else-if chain; kind init) and, kind inner, the names
    declared in the heads of else-if branches (the later branches see them) or between the cases of a
    switch (the later cases see them; the first declaration of a name there counts: the cases share one scope,
    so a later one is none, only a statement that may declare it). No scratch struct can carry those."""
    c = fn.c
    names, loops, bad = scope(fn, ch.a, inst)

    def merge(got, why, owner):
        for n, loc in got.items():
            if ch.kind == 'switch' and n in names and names[n].owner is not None:
                continue
            if loc.kind != 'unparsed':
                loc.why = why
            loc.owner, loc.order = owner, len(names)
            names.pop(n, None)
            names[n] = loc

    def take(lo, hi, how, kind, why, owner):
        got = {}
        d, cut = read_decl(c, lo, hi, how, {l.type for l in names.values() if l.type}, fn.macros)
        if d is not None:
            _take(fn, d, kind, None, None, None, got)
        elif cut is not None:
            _unparsed(cut, c[lo].line, got)
        merge(got, why, owner)

    if ch.kind == 'switch':                             # "switch (int v = f(); k)": v is the switch's own
        head = Stmt('switch', ch.a, ch.b, (ch.a + 2, _close(c, ch.a + 1, ch.b)))
        for a, e, how in head_parts(c, head):
            take(a, e, how, 'init', 'declared in the head of the switch of the chain itself', None)
    if ch.kind == 'elseif':
        for b in ch.branches:
            if b.cond is None:
                continue
            where = 'declared in the head of the branch at line %d of the chain' % c[b.ca].line
            if b.init:
                take(b.init[0], b.init[1], 'stmt', 'inner' if b.n else 'init',
                     where if b.n else 'the selector of the chain itself', b.n)
            take(b.cond[0], b.cond[1], 'cond', 'inner', where, b.n)
    elif ch.kind == 'switch':
        for b in ch.branches:
            for st in b.stmts if not b.wrapped else ():
                if st.kind != 'simple':
                    continue
                where = 'declared between the cases of the switch (line %d)' % c[st.a].line
                if _glued(c, st.a, st.b):
                    got = {}
                    _unparsed(_declarable(c, st.a, st.b, 'stmt', fn.macros), c[st.a].line, got)
                    merge(got, where, b.n)
                else:
                    take(st.a, st.b - 1, 'stmt', 'inner', where, b.n)
    return names, loops, bad


# ------------------------------------------------------------------------------------------------ chains

class Branch:
    """One branch of a chain. keys: [(text, 'str' or 'const')]; seen: keys compared in a condition that is
    not pure; why: why it is not extractable by key; default: the final else / default. Code indices: ca
    (first token after its "else"), cb (end), [ba, bb) the body (inside the braces if wrapped), cond, init,
    labels (case statements), else_at. Indices into toks: fl (first comment directly above), fa (first token,
    its "else" included), fb (end), [fba, fbb) the body with its comments. n: its number, line / last: lines."""
    __slots__ = ('n', 'keys', 'seen', 'why', 'default', 'ca', 'cb', 'ba', 'bb', 'stmts', 'wrapped', 'cond',
                 'init', 'labels', 'else_at', 'fl', 'fa', 'fb', 'fba', 'fbb', 'info', 'line', 'last')

    def __init__(self):
        self.keys, self.seen, self.why, self.default = [], [], [], False
        self.cond = self.init = self.else_at = self.info = None
        self.labels = []

    def first(self):
        return self.else_at if self.else_at is not None else self.ca

    def label(self):
        return ' '.join(keyshow(k) for k in self.keys) or ('default' if self.default else '(no key)')


class Chain:
    """kind (flat, elseif, series, switch), key (token texts), [a, b) the code range of its statements,
    branches, init (range of the selector's init statement), problems, fa / fb (range in toks), braced
    (False: the chain is the unbraced sub-statement of an if, a loop ...)."""
    __slots__ = ('kind', 'key', 'a', 'b', 'branches', 'init', 'problems', 'fa', 'fb', 'line', 'braced')

    def __init__(self, kind, key, a, b):
        self.kind, self.key, self.a, self.b = kind, key, a, b
        self.branches, self.init, self.problems, self.braced = [], None, [], True


def keyshow(k):
    return '"%s"' % show(k[0], 40) if k[1] == 'str' else k[0]


_ESCAPES = {'n': '\n', 't': '\t', 'r': '\r', 'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v'}


def _unescape(s):
    def one(m):
        x = m.group(1)
        try:
            return chr(int(x[1:], 16)) if x[0] in 'xuU' and len(x) > 1 else chr(int(x, 8)) if x[0] in '01234567' else _ESCAPES.get(x, x)
        except ValueError:
            return m.group(0)
    return re.sub(r'\\(x[0-9a-fA-F]+|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|[0-7]{1,3}|.)', one, s)


def named(k):
    """True for a key that is a named constant (not a string, number or character literal)."""
    return k[1] == 'const' and re.match(r'[A-Za-z_]', k[0]) is not None and "'" not in k[0]


def keyval(k):
    """The value of a key, as the comparison of the chain sees it: "ab" and "a\\x62" are one key, and so are
    10, 0xA, 012, 'A' and 65. A named constant is its name. A key whose comparison the tool cannot work out
    is ('?', its text, why): a string with \\0 (std::string == const char * stops there) or an escape above \\xff, a
    number with a suffix, beyond 2^24 (a float key merges 16777217 with 16777216; beyond int the usual arithmetic
    conversions decide) or not whole, a character
    literal with a prefix, more than one character or a value above 127 (char may be signed)."""
    text, kind = k
    if kind == 'str':
        s = _unescape(text)
        if '\0' in s:
            return '?', text, 'it holds \\0, where a comparison with a std::string stops'
        if '\\u' in text or '\\U' in text or any(ord(x) > 255 for x in s):
            return '?', text, 'it holds an escape the tool does not read as one byte'
        return 's', s
    if named(k):
        return 'k', text
    if text[:1] == "'":
        s = _unescape(text[1:-1])
        if len(s) != 1 or not 0 < ord(s) < 128:
            return '?', text, 'a character literal of more than one character or a value outside 1-127'
        return 'n', ord(s)
    m = re.fullmatch(r"([-+]?)(0[xX][0-9a-fA-F']+|0[bB][01']+|[0-9][0-9']*)", text)
    if m:
        d = m.group(2).replace("'", '').lower()
        try:
            v = int(d, 16) if d[:2] == '0x' else int(d[2:], 2) if d[:2] == '0b' else int(d, 8) if len(d) > 1 and d[0] == '0' else int(d)
        except ValueError:
            v = None
        if v is not None and v <= 2 ** 24:              # (above 2^24 a float key merges neighbours: 16777217 == 16777216.0f)
            return 'n', -v if m.group(1) == '-' else v
    return '?', text, ('a number with a suffix, a prefix, a fraction or a value beyond 2^24 (a float key would merge it with a '
                       'neighbour; beyond int the conversions decide): its comparison depends on the type of the key')


def _calls(key):
    """True if the key expression (token texts) holds a call: a "(" after a name, ")", "]", "}" ("Gen{}()") or a
    template argument list that is not that of a cast ("Next<int>()")."""
    for j, x in enumerate(key):
        if x != '(' or not j:
            continue
        p = key[j - 1]
        if p in (')', ']', '}') or _name(p):
            return True
        if p in ('>', '>>'):
            depth, i = 0, j - 1
            while i >= 0:
                depth += {'>': 1, '>>': 2, '<': -1}.get(key[i], 0)
                if depth <= 0:
                    break
                i -= 1
            if i <= 0 or key[i - 1] not in ('static_cast', 'const_cast', 'reinterpret_cast', 'dynamic_cast'):
                return True
    return False


def key_problems(rel, ch):
    """Why the keys of the chain cannot be told apart the way its comparisons tell them apart."""
    out, ks = [], [(b, k) for b in ch.branches for k in b.keys + b.seen]
    for b, k in ks:
        v = keyval(k)
        if v[0] == '?':
            out.append('%s:%d: the key %s of the branch %s: %s; the tool cannot tell whether it equals another key'
                       % (rel, b.line, keyshow(k), b.label(), v[2]))
    tests = sum(1 for b in ch.branches if b.cond is not None) + sum(max(0, len(b.keys) - 1) for b in ch.branches)
    effect = '(' if _calls(ch.key) else next((x for x in ch.key if x in _ASSIGN), None)
    if ch.kind != 'switch' and effect and tests > 1:    # (a switch evaluates its key once, like a lookup)
        k = ' '.join(ch.key)
        out.append('%s:%d: the key expression "%s" holds %s: the chain evaluates it at each of its %d tests, a lookup once (%s)' % (
            rel, ch.line, k, 'a call' if effect == '(' else '"%s"' % effect, tests,
            'give the chain a selector first: "if (auto sel = %s; sel == ...) ... else if (sel == ...)", which is the same only if '
            'it has no side effect and gives one value at every test: not for Rand' % k if ch.kind != 'series' else
            'a series on it is no dispatch if it may give another value at each test, as Rand does: each if may match on its own; '
            'else a selector "auto sel = %s;" before the series is the same only if it has no side effect' % k))
    kinds = {named(k) for b, k in ks}
    if ch.kind != 'switch' and len(kinds) > 1:      # (a switch refuses two labels of one value itself)
        k1 = next(k for b, k in ks if named(k))
        k2 = next(k for b, k in ks if not named(k))
        out.append('%s:%d: the chain compares the key with named constants (%s) and with literals (%s): the tool cannot tell '
                   'whether a constant equals a literal of another branch, and one register.line cannot name both'
                   % (rel, ch.line, keyshow(k1), keyshow(k2)))
    return out


def _literal(c, lo, hi, locals_, macros=()):
    """The key that c[lo:hi] is: (text, 'str') for a plain string literal, (text, 'const') for a number, a
    character literal or a named constant; None for anything else, also for a name (or the first part of a
    qualified one) in locals_: a registration line outside the function cannot name a local of it; and for
    a name with a part that is a macro of the tree (macros): "#define TWO 2 | 4" is no constant."""
    n = hi - lo
    if n == 1:
        t = c[lo]
        if t.kind == STRING and t.text[:1] == '"' and t.text[-1:] == '"' and len(t.text) >= 2:
            return (t.text[1:-1], 'str')
        if t.kind in (NUMBER, CHAR):
            return (t.text, 'const')
    if n == 2 and c[lo].text in ('-', '+') and c[lo + 1].kind == NUMBER:
        return (c[lo].text + c[lo + 1].text, 'const')
    if n % 2 == 1 and all((t.kind == IDENT and t.text not in KEYWORDS) if (j - lo) % 2 == 0 else t.text == '::'
                          for j, t in enumerate(c[lo:hi], lo)) and c[lo].text not in locals_ and not any(t.text in macros for t in c[lo:hi]):
        return (''.join(texts(c, lo, hi)), 'const')
    return None


_LOOSE = {'&', '^', '|', '&&', '||', '?', ':', ',', 'and', 'or', 'bitand', 'bitor', 'xor', 'and_eq', 'or_eq', 'xor_eq'} | (
    _ASSIGN - {'++', '--'})


def loose_op(key):
    """The first operator at the top level of the key expression (token texts) that binds less tightly
    than ==, or None: with it, "KEY == 1" is not (KEY) == 1 ("x & 0xF == 1" is x & (0xF == 1)). A "&" after
    no operand is the address-of operator, which binds tightly."""
    depth = 0
    for j, x in enumerate(key):
        if x in _OPEN:
            depth += 1
        elif x in _CLOSE:
            depth -= 1
        elif depth == 0 and x in _LOOSE and not (x in ('&', '&&') and not (j and re.search(r'[\w"\')\]>]$', key[j - 1]))):
            return x
    return None


def _unparen(tx):
    """Token texts without the parentheses that enclose all of them."""
    while len(tx) >= 2 and tx[0] == '(' and tx[-1] == ')':
        depth = 0
        for j, x in enumerate(tx):
            depth += (x in _OPEN) - (x in _CLOSE)
            if depth == 0 and j < len(tx) - 1:
                return tx
        tx = tx[1:-1]
    return tx


def cond_keys(c, lo, hi, key, locals_, macros=()):
    """A condition against the key -> (keys, seen, why): keys if it is pure; else why it is not, and the
    keys it compares anyway (locals_, macros: see _literal)."""
    keys, why, k = [], [], len(key)
    lo, hi = _strip(c, lo, hi)
    op = loose_op(key)
    if op:
        why.append('the key expression "%s" holds "%s" at its top level, which binds less tightly than ==: "%s == x" '
                   'is not (%s) == x (write the key in parentheses, in the code and in the job)' % (' '.join(key), op, ' '.join(key), ' '.join(key)))
    for a, b in ([] if op else _split(c, lo, hi, '||')):
        a, b = _strip(c, a, b)
        if texts(c, a, a + k) == key and a + k < b and c[a + k].text == '==':
            lit = _literal(c, a + k + 1, b, locals_, macros)
            if lit:
                if lit not in keys:
                    keys.append(lit)
            else:
                why.append('it compares the key with "%s", which is not a literal or a named constant (a local of the function '
                           'and a macro of the tree are none)' % show(' '.join(texts(c, a + k + 1, b)), 40))
        else:
            why.append('the term "%s" is not a comparison of the key' % show(' '.join(texts(c, a, b)), 50))
    if not why:
        return keys, [], []
    seen = []
    for p in range(lo, hi - k - 1):
        if (texts(c, p, p + k) == key and c[p + k].text == '==' and c[p - 1].text not in ('.', '->', '::')):
            lit = _literal(c, p + k + 1, p + k + 2, locals_)    # (a macro too: the chain is found, and says why)
            if lit and lit not in seen:
                seen.append(lit)
    return [], seen, why


def _autokey(c, lo, hi):
    """The key expression a condition seems to compare with a literal (survey without KEYEXPR), or None."""
    lo, hi = _strip(c, *_split(c, lo, hi, ';')[-1])
    a, b = _strip(c, *_split(c, lo, hi, '||')[0])
    for j in range(a, b - 1):
        if c[j].text == '==' and c[j].kind == PUNCT:
            if j > a and b - j == 2 and c[j + 1].kind in (STRING, NUMBER, CHAR) and all(
                    (t.kind in (IDENT, NUMBER) and t.text not in KEYWORDS) or t.text in ('.', '->', '::', '(', ')', '[', ']')
                    for t in c[a:j]):
                return texts(c, a, j)
            return None
    return None


def _uses_key(c, key, lo, hi):
    """True if the key expression (token texts) stands in c[lo:hi]."""
    return any(texts(c, j, j + len(key)) == key for j in range(lo, hi) if c[j].text == key[0])


def _lookup_shaped(c, ch, b):
    """True for a branch with a condition that compares no key but uses the key expression (in its condition
    or its init statement), or a final else / default whose body uses it: the shape of the lookup an earlier
    batch placed."""
    if b.default:
        return _uses_key(c, ch.key, b.ba, b.bb)
    return b.cond is not None and not b.keys and not b.seen and _uses_key(c, ch.key, (b.init or b.cond)[0], b.cond[1])


def _body(b, st):
    if st.kind == 'block':
        b.wrapped, b.stmts, b.ba, b.bb, b.cb = True, st.kids, st.a + 1, st.b - 1, st.b
    else:
        b.wrapped, b.stmts, b.ba, b.bb, b.cb = False, [st], st.a, st.b, st.b


def _ifbranch(fn, st, key, else_at):
    c = fn.c
    b = Branch()
    b.else_at, b.ca = else_at, st.a
    parts = _split(c, st.head[0], st.head[1], ';')
    if len(parts) == 2:
        b.init = parts[0]
    elif len(parts) > 2:
        b.why.append('its head has more than one ";"')
    b.cond = parts[-1]
    if c[st.a + 1].text != '(':
        b.why.append('it is an "if %s"' % c[st.a + 1].text)
    b.keys, b.seen, why = cond_keys(c, b.cond[0], b.cond[1], key, fn.declared(), fn.macros)
    b.why += why
    _body(b, st.kids[0])
    return b


def _ladder(st):
    """The ifs of an else-if ladder, each with the index of the "else" before it."""
    out, at = [], None
    while True:
        out.append((st, at))
        if len(st.kids) == 2 and st.kids[1].kind == 'if':
            st, at = st.kids[1], st.els
        else:
            return out


def _ifs(fn, items, i, key, anchor=None):
    """The chain that starts at the if statement items[i] -> (Chain or None, statements it takes). anchor:
    the tokens of an if that belongs to a series although it compares no key (the lookup an earlier job
    put there)."""
    c, st = fn.c, items[i]
    if key is None:
        for s, _ in _ladder(st):
            key = _autokey(c, s.head[0], s.head[1])
            if key:
                break
        if not key:
            return None, 1
    if len(st.kids) == 2:
        ch = Chain('elseif', key, st.a, st.b)
        for s, at in _ladder(st):
            ch.branches.append(_ifbranch(fn, s, key, at))
        last = _ladder(st)[-1][0]
        if len(last.kids) == 2:
            b = Branch()
            b.default, b.else_at, b.ca = True, last.els, last.els + 1
            _body(b, last.kids[1])
            ch.branches.append(b)
        n = 1
    else:
        ch = Chain('series', key, st.a, st.b)
        j = i
        while j < len(items) and items[j].kind == 'if' and len(items[j].kids) == 1:
            b = _ifbranch(fn, items[j], key, None)
            if not (b.keys or b.seen or (anchor and texts(c, items[j].a, items[j].b) == anchor)):
                break
            ch.branches.append(b)
            ch.b = items[j].b
            j += 1
        n = max(1, j - i)
        if len(ch.branches) == 1:
            ch.kind = 'elseif'
    if not any(b.keys or b.seen for b in ch.branches):
        return None, 1
    if ch.kind == 'series':                             # (each if is a statement of its own: nothing inherits an init)
        for b in ch.branches:
            if b.init:
                b.why.append('it has an init statement')
        return ch, n
    ch.init = ch.branches[0].init
    for b in ch.branches[1:]:
        if b.init:
            b.why.append('it has an init statement of its own')
    return ch, n


def _flat(fn, st, key):
    c = fn.c
    body = st.kids[0]
    if texts(c, *st.head) not in (['0'], ['false']) or body.kind != 'block' or not body.kids:
        return None
    if any(s.kind != 'if' or len(s.kids) != 1 for s in body.kids):
        return None
    key = key or next(filter(None, (_autokey(c, *s.head) for s in body.kids)), None)   # (the first if may be a lookup)
    if not key:
        return None
    ch = Chain('flat', key, st.a, st.b)
    for s in body.kids:
        b = _ifbranch(fn, s, key, None)
        if b.init:
            b.why.append('it has an init statement')
        ch.branches.append(b)
    return ch if any(b.keys or b.seen for b in ch.branches) else None


def _switch(fn, st, key):
    c = fn.c
    if key is not None and texts(c, *st.head) != key:
        return None
    ch = Chain('switch', texts(c, *st.head), st.a, st.b)
    body = st.kids[0]
    if body.kind != 'block':                           # (no chain: what stands under it is no branch of one)
        return None
    items, i = body.kids, 0
    while i < len(items) and items[i].kind not in _LABELS:
        ch.problems.append('%s: a statement before the first case label' % _where(c[items[i].a]))
        i += 1
    while i < len(items):
        b = Branch()
        while i < len(items) and items[i].kind in _LABELS:
            lab = items[i]
            b.labels.append(lab)
            if lab.kind == 'default':
                b.default = True
            else:
                lit = _literal(c, lab.head[0], lab.head[1], fn.declared(), fn.macros)
                if lit:
                    b.keys.append(lit)
                else:
                    b.why.append('the case label "%s" is not one constant (or it names a variable of %s, which a registration '
                                 'line cannot name, or a macro of the tree)' % (show(' '.join(texts(c, *lab.head)), 40), fn.name))
            i += 1
        group = []
        while i < len(items) and items[i].kind not in _LABELS:
            group.append(items[i])
            i += 1
        if b.default and b.keys:
            b.why.append('it shares its body with default')
        b.ca = b.labels[0].a
        if len(group) == 1 and group[0].kind == 'block':
            _body(b, group[0])
        else:
            b.wrapped, b.stmts, b.ba = False, group, b.labels[-1].b
            b.bb = b.cb = group[-1].b if group else b.ba
        ch.branches.append(b)
    return ch if ch.branches else None


def lead_start(src, fi):
    """Index in toks of the first of the comments that stand directly above the token fi: each on lines of
    its own, no empty line between them and the token."""
    toks = src.toks
    j = fi
    while j > 0 and toks[j - 1].kind == COMMENT:
        cm = toks[j - 1]
        if src.last_line(cm) + 1 != toks[j].line or (j > 1 and src.last_line(toks[j - 2]) >= cm.line):
            break
        j -= 1
    return j


def _coords(fn, ch):
    src, F, c = fn.src, fn.src.full, fn.c
    ch.fa, ch.fb, ch.line = F[ch.a], F[ch.b - 1] + 1, c[ch.a].line
    for n, b in enumerate(ch.branches):
        b.n = n
        b.fa = F[b.first()]
        b.fl = lead_start(src, b.fa)
    for n, b in enumerate(ch.branches):
        if ch.kind == 'switch' and not b.wrapped:
            b.fb = ch.branches[n + 1].fl if n + 1 < len(ch.branches) else F[ch.b - 1]
            b.fba, b.fbb = F[b.ba - 1] + 1, b.fb
        else:
            b.fb = F[b.cb - 1] + 1
            b.fba, b.fbb = (F[b.ba - 1] + 1, F[b.bb]) if b.wrapped else (F[b.ba], F[b.bb - 1] + 1)
        b.line = src.toks[b.fl].line
        b.last = src.last_line(src.toks[b.fb - 1]) if b.fb > b.fa else b.line


def chains(fn, key=None, anchor=None):
    """The chains of a function on the key (token texts; None: every chain the tool recognises) in source
    order, each followed by the chains nested in its branches. anchor: see _ifs."""
    out = []

    def walk(items, braced):
        i = 0
        while i < len(items):
            st, n, ch = items[i], 1, None
            if st.kind == 'switch':
                ch = _switch(fn, st, key)
            elif st.kind == 'do':
                ch = _flat(fn, st, key)
            elif st.kind == 'if':
                ch, n = _ifs(fn, items, i, key, anchor)
            if ch is None:
                if st.kind == 'block':
                    walk(st.kids, True)
                else:
                    for kid in st.kids:
                        walk(kid.kids if kid.kind == 'block' else [kid], kid.kind == 'block')
            else:
                ch.braced = braced
                _coords(fn, ch)
                if ch.kind in ('elseif', 'series') and not ch.branches[-1].default and i + n < len(items) and items[i + n].opaque:
                    ch.problems.append('%s: the statement after the chain holds a macro of the tree or cannot be read: it may be an '
                                       '"else" ("#define ELSE else") that continues the last if of the chain'
                                       % _where(fn.c[items[i + n].a]))
                out.append(ch)
                for b in ch.branches:
                    walk(b.stmts, b.wrapped or ch.kind == 'switch')
            i += n
    walk(fn.stmts, True)
    return out


# ----------------------------------------------------------------------------------------- body analysis

class Site:
    """A place of a body where a substitution applies. kind: final (the break that ends the branch), break,
    goto, return, drop, end (nothing in the old body: the text is appended). [a, b) code range, [fa, fb)
    range in toks, text: what stands there in the handler, label (goto), bare (the jump is the unbraced
    sub-statement of an if or a loop: its substitution has to be one statement)."""
    __slots__ = ('kind', 'a', 'b', 'fa', 'fb', 'text', 'label', 'line', 'new_line', 'bare')

    def __init__(self, kind, a, b, label='', bare=False):
        self.kind, self.a, self.b, self.label, self.text, self.new_line, self.bare = kind, a, b, label, None, 0, bare


class Info:
    """What analyse() found in a body: sites, problems [(line, text)], mentions {watched name: code index of
    its first free mention}, top (watched names the body declares at its top level), decl (... anywhere),
    ends (how it ends, for the survey), idents (every identifier in it), dropped (the entries of subst.drop
    it used), dead [(line, text, the jump before it)] statements that are never reached and stay."""
    __slots__ = ('sites', 'problems', 'mentions', 'top', 'decl', 'ends', 'idents', 'dropped', 'dead')


def macro_table(tree, dirs):
    """{macro name: the token texts of its bodies} of the #defines under the directories, in every file (an
    included file may have any name: .inc, .def, none)."""
    out = defaultdict(set)
    for d in dirs:
        for base, sub, files in os.walk(os.path.join(tree.root, d)):
            sub[:] = sorted(x for x in sub if x[:1] != '.')
            for f in sorted(files):
                rel = os.path.relpath(os.path.join(base, f), tree.root).replace(os.sep, '/')
                data = tree.data(rel)
                if b'define' not in data:
                    continue
                for t in T.lex(data, rel)[0]:
                    if t.kind == DIRECTIVE and T.directive_name(t) == 'define' and len(t.sub) > 2:
                        out[t.sub[2].text] |= {s.text for s in t.sub[3:]}
    return out


def defined(tree, rel):
    """The names that the file rel of the tree #defines or #undefs (empty for a file that does not exist)."""
    s = tree.src(rel)
    return {t.sub[2].text for t in s.code if t.kind == DIRECTIVE and T.directive_name(t) in ('define', 'undef')
            and len(t.sub) > 2} if s else set()


def _macro_hazard(name, macros, names, seen=None):
    """Why the macro of the tree is plainly unsafe in a body: its body (followed through the macros it uses)
    holds a jump, case or default, # or ##, __LINE__ and the like, or one of the names (the dispatcher's
    variables, the handler's parameters and names, the scratch object); '' if none of that."""
    seen = seen or set()
    if name in seen:
        return ''
    seen.add(name)
    body = macros[name]
    bad = body & (_POSITIONAL | set(_JUMPS) | set(_LABELS) | {'#', '##'} | set(names))
    if bad:
        return 'its body holds %s' % ', '.join(sorted(bad))
    for other in body & set(macros):
        why = _macro_hazard(other, macros, names, seen)
        if why:
            return 'it uses the macro %s: %s' % (other, why)
    return ''


def _name(x):
    return re.match(r'[A-Za-z_]\w*$', x) is not None and x not in KEYWORDS


def _path(tx):
    """The access path of an expression (token texts), or None if it is not one: names (a qualified name
    by its last part, a leading "::" left out), "." member, "*" for "->" and the unary "*", "[]" for an
    element, parentheses: e->name, (*e).name -> ("e", "*", ".", "name"); e[0].name -> ("e", "[]", ".", "name")."""
    tx = list(_unparen(tx))
    if tx[:1] == ['*']:                                 # (it applies to the whole postfix expression after it)
        p = _path(tx[1:]) if len(tx) > 1 else None
        return p + ('*',) if p is not None else None
    if tx[:1] == ['(']:
        depth = 0
        for i, x in enumerate(tx):
            depth += (x in _OPEN) - (x in _CLOSE)
            if depth == 0:
                break
        p, i = _path(tx[1:i]) if i > 1 else None, i + 1
        if p is None:
            return None
    else:
        i = 1 if tx[:1] == ['::'] else 0
        if i >= len(tx) or not _name(tx[i]):
            return None
        p, i = (tx[i],), i + 1
        while i + 1 < len(tx) and tx[i] == '::' and _name(tx[i + 1]):
            p, i = (tx[i + 1],), i + 2
    while i < len(tx):
        if tx[i] in ('.', '->') and i + 1 < len(tx) and _name(tx[i + 1]):
            p, i = p + ('*',) * (tx[i] == '->') + ('.', tx[i + 1]), i + 2
        elif tx[i] == '[':
            depth, j = 0, i
            while True:
                depth += (tx[j] in _OPEN) - (tx[j] in _CLOSE)
                if depth == 0:
                    break
                j += 1
            p, i = p + ('[]',), j + 1
        else:
            return None
    return p


def _opener(c, i, lo):
    """c[i] is ")" or "]": the index of the bracket it closes (lo if none does)."""
    depth = 0
    while i > lo:
        x = c[i].text if c[i].kind == PUNCT else ''
        depth += (x in _CLOSE) - (x in _OPEN)
        if depth == 0:
            return i
        i -= 1
    return lo


def _target(c, j, lo, hi):
    """The range of what the assignment operator c[j] ("=", "+=", "++", "--", "or_eq" ...) assigns: for "++" /
    "--" after an operand the postfix expression before it (not past the ")" of the head of an if, a loop or a
    switch), before one the unary expression after it; else
    the left operand, back to a ";", "{", "}", ",", "?", ":", an open bracket, another assignment, a word
    like return, or the ")" of the head of an if, a loop or a switch."""
    x = c[j].text
    if x in ('++', '--'):
        p = c[j - 1]
        if (p.kind == IDENT and p.text not in KEYWORDS) or p.kind in (NUMBER, STRING, CHAR) or p.text in (')', ']'):
            i = j - 1
            while i >= lo and (c[i].text in ('.', '->', '::') or (c[i].kind == IDENT and c[i].text not in KEYWORDS)
                               or (c[i].kind == PUNCT and c[i].text in (')', ']'))):
                if c[i].text in (')', ']'):
                    o = _opener(c, i, lo)
                    if c[i].text == ')' and o > lo and c[o - 1].text in ('if', 'while', 'for', 'switch', 'catch'):
                        break                           # ("if (c) n->x++;": the head is no part of it)
                    i = o - 1
                else:
                    i -= 1
            return i + 1, j
        e = j + 1
        while e < hi and c[e].text in ('*', '&', '++', '--', '+', '-', '!', '~') and c[e].kind == PUNCT:
            e += 1
        while e < hi and (c[e].text in ('.', '->', '::', '(', '[') or (c[e].kind == IDENT and c[e].text not in KEYWORDS)):
            e = _close(c, e, hi) + 1 if c[e].text in ('(', '[') else e + 1
        return j + 1, e
    i = j - 1
    while i >= lo:
        t = c[i]
        if t.kind == PUNCT and t.text in (')', ']'):
            o = _opener(c, i, lo)
            if t.text == ')' and o > lo and c[o - 1].text in ('if', 'while', 'for', 'switch', 'catch'):
                break
            i = o - 1
            continue
        if (t.kind == PUNCT and t.text in (';', '{', '}', ',', '?', ':', '(', '[')) or (t.text in _ASSIGN and t.text not in ('++', '--')) \
                or (t.kind == IDENT and t.text in ('return', 'throw', 'case', 'else', 'do', 'co_return', 'co_yield')):
            break
        i -= 1
    return i + 1, j


def key_writes(c, key, lo, hi, through=True):
    """The code indices in c[lo:hi] of the targets of assignments ("=", "|=", "or_eq", "++", "--") that may
    change the key expression (token texts): the target is the key, a leading part of it (the "e" of
    "e->name") or a member or element of it, however written ("(*e).name", "e[0].name", "(e)->name",
    "::g" for "g"); a name that stands elsewhere in the key (the "i" of "a[i]"); and, when a target or the
    key is no plain path of names ("f(e).name", "x + y"), any target that holds a name of the key: in doubt,
    assigned. through=False: what is assigned through a pointer of the key ("k->x", "*k") does not count
    (a parameter by value: the copy shares what it points to)."""
    def norm(p):
        return tuple('[]' if x == '*' else x for x in p) if through else p

    def names(tx):
        return {x for n, x in enumerate(tx) if _name(x) and not (n and tx[n - 1] in ('.', '->'))}
    K, ks = _path(key), names(key)
    if K is not None:
        K = norm(K)
    out = []
    for j in range(lo, hi):
        if c[j].text not in _ASSIGN or c[j].kind in (STRING, CHAR, NUMBER):
            continue
        a, e = _target(c, j, lo, hi)
        tx = texts(c, a, e)
        T = _path(tx) if tx else None
        if T is None or K is None:
            hit = bool(names(tx) & ks)
        else:
            T = norm(T)
            hit = T[0] in ks - {K[0]} or K[:len(T)] == T or (T[:len(K)] == K and (through or T[len(K):len(K) + 1] != ('*',)))
        if hit:
            out.append(a if a < e else j)
    return out


def _arrows(c, lo, hi):
    """The code indices of the "->" in c[lo:hi] that start the trailing return type of a lambda ("[](float v) -> T
    {"): the name after one is a type, no member."""
    return {a for i, j, o, e in _lambdas(c, lo, hi) for a in [_top(c, j + 1, o, ('->',))] if a < o}


def _free(c, j, names, arrows=()):
    """True if the name c[j] stands free: not after ".", "->" (unless it starts a trailing return type: arrows)
    or "::", and not before "::" unless names (of the dispatcher) has it from a declaration the tool cannot read:
    a local type or alias ("Kind::A")."""
    if j and c[j - 1].text in ('.', '->', '::') and j - 1 not in arrows:
        return False
    return not (j + 1 < len(c) and c[j + 1].text == '::') or (c[j].text in names and names[c[j].text].kind == 'unparsed')


def analyse(fn, ch, b, names, watch, macros=None, drops=()):
    """Reads the body of branch b. names: {name: Local} of the dispatcher; watch: the identifiers whose free
    mentions are recorded; drops: [(line, text or None)] statements the job lists as unreachable."""
    c, F = fn.c, fn.src.full
    info = Info()
    info.sites, info.problems, info.mentions, info.top, info.decl, info.dropped, info.dead = [], [], {}, set(), set(), [], []
    info.idents = {t.text for t in c[b.ba:b.bb] if t.kind == IDENT}
    macros = macros or {}
    types = {loc.type for loc in names.values() if loc.type}   # "T(x);" declares x where T is a type
    arrows = _arrows(c, b.ba, b.bb)

    def problem(i, text):
        info.problems.append((c[i].line, text))

    def scan(lo, hi, scopes, how='stmt'):
        d, cut = read_decl(c, lo, hi, how, types, fn.macros)
        if d is not None and (c[d.tlo].text in names or any(c[d.tlo].text in s for s in scopes)):
            d = None                                    # "i * j;": i is a variable, so this is an expression
        mine = {dd.name: dd.sfx for dd in d.ds if dd.name is not None} if d is not None else {}

        def walk(a, e):
            later = []                                  # (end of a declarator, its name): the name's scope starts there,
            for i in range(a, e):                       # after the array suffix ("char x[sizeof(x)]": the outer x)
                while later and later[0][0] <= i:
                    scopes[-1].add(later.pop(0)[1])
                t = c[i]
                if t.kind != IDENT or t.text not in watch or not _free(c, i, names, arrows):
                    continue
                if i in mine:
                    later.append((mine[i], t.text))
                    info.decl.add(t.text)
                    if len(scopes) == 1:
                        info.top.add(t.text)
                elif not any(t.text in s for s in scopes):
                    info.mentions.setdefault(t.text, i)
                    if cut is not None and t.text in cut:   # (it may declare the name: bound in doubt, but declared too)
                        info.decl.add(t.text)
                        if len(scopes) == 1:
                            problem(i, 'the statement "%s", which the tool cannot read and which may declare %s at the top '
                                    'level of the body' % (show(' '.join(texts(c, lo, hi)), 40), t.text))
            for _, n in later:
                scopes[-1].add(n)
        if d is not None and d.colon is not None:       # a range-for reads its range before its variable exists
            walk(d.colon + 1, hi)
            walk(lo, d.colon)
        else:
            walk(lo, hi)

    def head(st, scopes):
        for a, e, how in head_parts(c, st):
            scan(a, e, scopes, how)

    dropped = set()

    def is_drop(st):
        for n, (line, text) in enumerate(drops):
            if c[st.a].line == line and (text is None or ''.join(texts(c, st.a, st.b)) == ''.join(text.split())):
                return n
        return None

    def visit(items, scopes, brk, cont, sw, bare=False):
        prev = None
        for st in items:
            k = st.kind
            n = is_drop(st) if drops else None
            if n is not None:
                dropped.add(n)
                what = show(' '.join(texts(c, st.a, st.b)), 40)
                if _has_label(st):
                    problem(st.a, 'a statement ("%s") that the job drops as unreachable although it is or holds a label, or may '
                            'hide one (a statement the tool cannot read): a label can be reached' % what)
                elif st.kind == 'simple' and read_decl(c, st.a, st.b - 1, 'stmt', types, fn.macros) != (None, None):
                    problem(st.a, 'a statement ("%s") that the job drops as unreachable although it declares a name (or may): the '
                            'statements after it see that declaration' % what)
                elif prev is not None and prev.kind in _JUMPS:
                    info.sites.append(Site('drop', st.a, st.b))
                    continue                            # (prev stays: what follows a dropped statement is unreachable too)
                else:
                    problem(st.a, 'a statement ("%s") that the job drops as unreachable although it does not directly follow an '
                            'unconditional break, return, goto or continue in the same block' % what)
            elif prev is not None and prev.kind in _JUMPS and not _has_label(st):
                info.dead.append((c[st.a].line, show(' '.join(texts(c, st.a, st.b)), 40), prev.kind))
            prev = st
            if k == 'simple':
                why = _glued(c, st.a, st.b)
                if why:
                    problem(st.a, 'the statement "%s", which the tool cannot read: %s' % (show(' '.join(texts(c, st.a, st.b)), 40), why))
                scan(st.a, st.b - 1, scopes)
            elif k == 'block':
                visit(st.kids, scopes + [set()], brk, cont, False)
            elif k == 'if':
                sc = scopes + [set()]
                head(st, sc)
                for kid in st.kids:
                    visit([kid], sc + [set()], brk, cont, False, True)
            elif k in ('for', 'while'):
                sc = scopes + [set()]
                head(st, sc)
                visit(st.kids, sc + [set()], True, True, False, True)
            elif k == 'do':
                visit(st.kids, scopes + [set()], True, True, False, True)
                scan(st.head[0], st.head[1], scopes, 'expr')
            elif k == 'switch':
                sc = scopes + [set()]
                head(st, sc)
                kid = st.kids[0]
                visit(kid.kids if kid.kind == 'block' else [kid], sc + [set()], True, cont, kid.kind == 'block', kid.kind != 'block')
            elif k == 'try':
                for kid in st.kids:
                    visit([kid], scopes, brk, cont, False)
            elif k == 'catch':
                sc = scopes + [set()]
                head(st, sc)
                visit(st.kids, sc, brk, cont, False)
            elif k in _LABELS:
                if not sw:
                    problem(st.a, 'a case label inside a nested block')
                if k == 'case':
                    scan(st.head[0], st.head[1], scopes, 'expr')
            elif k == 'label':
                problem(st.a, 'the label "%s"' % c[st.a].text)
            elif k == 'break':
                if st is final:
                    info.sites.append(Site('final', st.a, st.b))
                elif not brk:
                    info.sites.append(Site('break', st.a, st.b, bare=bare))
            elif k == 'continue':
                if cont == 'flat':
                    problem(st.a, '"continue" that leaves the do-while(0) of the flat chain, like a break (write it as break)')
                elif not cont:
                    problem(st.a, '"continue" that belongs to a loop of the dispatcher')
            elif k == 'return':
                if st.b - st.a == 2:
                    info.sites.append(Site('return', st.a, st.b, bare=bare))
                else:
                    scan(st.a, st.b, scopes, 'expr')
                    problem(st.a, 'a return with a value')
            elif k == 'goto':
                info.sites.append(Site('goto', st.a, st.b, c[st.a + 1].text, bare))
            if k in ('case', 'default', 'label') and st.kids:   # (a label as the sub-statement of an if or a loop)
                visit(st.kids, scopes, brk, cont, False, bare)

    live =[st for st in b.stmts if not (drops and is_drop(st) is not None)]
    last = live[-1] if live else None
    final = last if ch.kind in ('flat', 'switch') and last is not None and last.kind == 'break' else None
    visit(b.stmts, [set()], False, 'flat' if ch.kind == 'flat' else False, False)
    info.dropped = dropped
    leaves = _leaves_seq(live)
    info.ends = ('nothing' if last is None else last.kind if last.kind in _JUMPS else 'a jump on every path' if leaves
                 else 'the end of the block')
    if not leaves:
        if ch.kind in ('flat', 'switch') and b.n + 1 < len(ch.branches):
            problem(b.cb - 1, 'no break, return or goto at its end: it falls through into the next %s'
                    % ('test' if ch.kind == 'flat' else 'case'))
            info.ends = 'falls through'
        else:
            info.sites.append(Site('end', b.bb, b.bb))
    for i, j, o, e in _lambdas(c, b.ba, b.bb):
        if any(y.text in ('&', '&&') for y in c[i + 1:j]):
            used = sorted({y.text for y in c[i:e] if y.kind == IDENT and y.text in names})
            if used:
                problem(i, 'a lambda that captures by reference and mentions %s' % ', '.join(used))
    for i in range(b.ba, b.bb):
        t = c[i]
        x = t.text
        if t.kind == DIRECTIVE:
            problem(i, 'a preprocessor directive')
        elif t.kind == IDENT:
            if x in ('static', 'thread_local'):
                problem(i, 'a %s local' % x)
            elif x in _POSITIONAL:
                problem(i, '%s: its value follows the function or the line' % x)
            elif x in _COROUTINE:
                problem(i, x)
            elif x == 'this':
                problem(i, '"this": a handler is no member function')
            elif x == 'decltype':
                problem(i, 'decltype: the type of a name the handler binds is a reference there')
            elif x in macros:                           # (it may hide a label, a jump, a declaration, a name)
                problem(i, 'the macro %s: %s' % (x, _macro_hazard(x, macros, watch) or 'a macro of the tree, which the tool '
                                                 'cannot read: it may hide a label, a jump or a declaration'))
    for s in info.sites:
        s.fa, s.fb = (F[s.a], F[s.b - 1] + 1) if s.b > s.a else (b.fbb, b.fbb)
        s.line = c[s.a].line if s.b > s.a else fn.src.toks[b.fb - 1].line if b.fb > b.fa else b.line
        if s.fb - s.fa != s.b - s.a:
            problem(s.a, 'a comment inside the statement "%s", which is substituted' % ' '.join(texts(c, s.a, s.b)))
    info.sites.sort(key=lambda s: (s.fa, s.fb))
    return info


# ---------------------------------------------------------------------------------------------- the plan

def pascal(key):
    return ''.join(p[:1].upper() + p[1:] for p in re.findall(r'[A-Za-z0-9]+', key))


def quoted(pattern, word):
    """For each place of word in the pattern: True if it is the whole of one plain string literal "word" that
    no other literal is glued to, 'part' if it stands in any other way inside a string or character literal
    (raw, prefixed, with more text, concatenated: the key would not be its value), False outside literals."""
    code = [t for t in frag(pattern) if t.kind != COMMENT]
    out = set()
    for j, t in enumerate(code):
        if re.search(r'\b%s\b' % word, t.text):
            if t.kind not in (STRING, CHAR):
                out.add(False)
            elif t.text == '"%s"' % word and not any(0 <= n < len(code) and code[n].kind == STRING for n in (j - 1, j + 1)):
                out.add(True)
            else:
                out.add('part')
    return out


def fill(pattern, **values):
    return re.sub(r'\b(%s)\b' % '|'.join(values), lambda m: values[m.group(1)], pattern)


_JOB = {'source': {'file': 'text', 'function': 'text', 'key': 'text', 'first_key': 'key', 'index': 'int', 'includes': 'texts'},
        'branches': None,
        'handler': {'signature': 'text', 'params': 'texts', 'prefix': 'text', 'names': 'table', 'file': 'text', 'files': 'table',
                    'includes': 'texts'},
        'scratch': {'struct': 'text', 'param': 'text', 'instance': 'text', 'file': 'text', 'mode': 'text', 'includes': 'texts'},
        'subst': {'end': 'text', 'break': 'text', 'goto': 'table', 'return': 'text', 'drop': None},
        'replacement': 'text', 'replace_chain': 'bool', 'replacement_placed': 'bool',
        'register': {'file': 'text', 'function': 'text', 'signature': 'text', 'line': 'text', 'alias': 'text', 'includes': 'texts'},
        'macros_from': 'texts'}
_KINDS = {'text': ('a text', lambda v: isinstance(v, str)),
          'int': ('a whole number', lambda v: isinstance(v, int) and not isinstance(v, bool)),
          'bool': ('true or false', lambda v: isinstance(v, bool)),
          'key': ('a text or a number', lambda v: isinstance(v, (str, int, float)) and not isinstance(v, bool)),
          'texts': ('a list of texts', lambda v: isinstance(v, list) and all(isinstance(x, str) for x in v)),
          'table': ('an object of texts', lambda v: isinstance(v, dict) and all(isinstance(x, str) for x in v.values()))}


def load_job(path):
    try:
        with open(path, encoding='utf-8-sig') as f:
            job = json.load(f)
    except (OSError, ValueError) as e:
        raise Usage('job file %s: %s' % (path, e))
    return check_job(job)


def check_job(job):
    """The job with every text as the sources are held (Latin-1) and the optional fields filled in. A field
    that is null counts as absent; a wrong type, an unknown field or a bad path is a usage error."""
    def conv(v):
        return l1(v) if isinstance(v, str) else [conv(x) for x in v] if isinstance(v, list) else {
            conv(k): conv(x) for k, x in v.items() if x is not None} if isinstance(v, dict) else v

    def typed(v, kind, name):
        if not _KINDS[kind][1](v):
            raise Usage('job: "%s" must be %s' % (name, _KINDS[kind][0]))

    def keytext(v):
        return v if isinstance(v, str) else str(v)

    if not isinstance(job, dict):
        raise Usage('the job is not a JSON object')
    job = conv(job)
    for k, v in job.items():
        if k not in _JOB:
            raise Usage('job: unknown field "%s"' % k)
        if isinstance(_JOB[k], dict):
            if not isinstance(v, dict):
                raise Usage('job: "%s" must be an object' % k)
            for kk, vv in v.items():
                if kk not in _JOB[k]:
                    raise Usage('job: unknown field "%s.%s"' % (k, kk))
                if _JOB[k][kk]:
                    typed(vv, _JOB[k][kk], '%s.%s' % (k, kk))
        elif _JOB[k]:
            typed(v, _JOB[k], k)
    for k, need in (('source', ('file', 'function', 'key')), ('handler', ('signature', 'file'))):
        for kk in need:
            if not isinstance(job.get(k, {}).get(kk), str):
                raise Usage('job: "%s.%s" is missing' % (k, kk))
    br = job.get('branches')
    if not (br == 'all' or (isinstance(br, list) and all(_KINDS['key'][1](x) for x in br))):
        raise Usage('job: "branches" must be "all" or a list of keys (texts or numbers)')
    if isinstance(br, list):
        job['branches'] = [keytext(x) for x in br]
    if 'first_key' in job['source']:
        job['source']['first_key'] = keytext(job['source']['first_key'])
    def includes(group, field):
        for x in group.setdefault('includes', []):
            if not re.fullmatch(r'#[ \t]*include[ \t]*(<[^<>\n]+>|"[^"\n]+")', x):
                raise Usage('job: %s.includes: "%s" is not one line #include "file" or #include <file>' % (field, x))

    def words(text, what):
        """(the identifiers, the words inside literals) of the text, its comments left out."""
        code = [t for t in frag(text, what) if t.kind != COMMENT]
        return ({t.text for t in code if t.kind == IDENT},
                {w for t in code if t.kind in (STRING, CHAR) for w in re.findall(r'\w+', t.text)})

    includes(job['source'], 'source')
    h = job['handler']
    for k, v in (('params', []), ('prefix', ''), ('names', {}), ('files', {}), ('includes', [])):
        h.setdefault(k, v)
    includes(h, 'handler')
    if 'NAME' not in words(h['signature'], 'handler.signature')[0]:
        raise Usage('job: handler.signature has no NAME (outside comments and literals)')
    sc = job.get('scratch')
    if sc is not None:
        for kk in ('struct', 'param'):
            if not isinstance(sc.get(kk), str):
                raise Usage('job: "scratch.%s" is missing' % kk)
        sc.setdefault('instance', sc['param'])
        includes(sc, 'scratch')
        if sc.setdefault('mode', 'own') not in ('own', 'refs'):
            raise Usage('job: scratch.mode must be "own" or "refs"')
        for kk in ('struct', 'param', 'instance'):
            if not re.fullmatch(r'[A-Za-z_]\w*', sc[kk]) or sc[kk] in KEYWORDS:
                raise Usage('job: scratch.%s "%s" is not a name' % (kk, sc[kk]))
    su = job.setdefault('subst', {})
    su.setdefault('goto', {})
    su.setdefault('drop', [])
    if not isinstance(su['drop'], list):
        raise Usage('job: "subst.drop" must be a list')
    seen = []
    for d in su['drop']:
        if not isinstance(d, dict) or not _KINDS['int'][1](d.get('line')) or not isinstance(d.get('text', ''), str) or set(d) - {'line', 'text'}:
            raise Usage('job: an entry of subst.drop is {"line": number, "text": text}, "text" optional')
        dt = ''.join(d.get('text', '').split())        # (two entries one statement could match: the second would match none)
        if any(line == d['line'] and (not t or not dt or t == dt) for line, t in seen):
            raise Usage('job: subst.drop lists line %d twice' % d['line'])
        seen.append((d['line'], dt))
    job.setdefault('replacement', '')
    job.setdefault('replace_chain', False)
    job.setdefault('replacement_placed', False)
    reg = job.get('register')
    if reg is not None:
        for kk in ('file', 'function', 'line'):
            if not isinstance(reg.get(kk), str):
                raise Usage('job: "register.%s" is missing' % kk)
        includes(reg, 'register')
        for kk, need in (('line', ('KEY', 'NAME')), ('alias', ('ALIAS',))):   # (in the code: one in a comment says nothing)
            ids, lits = words(reg[kk], 'register.' + kk) if kk in reg else (set(), set())
            for w in need if kk in reg else ():
                if w not in (ids if w == 'NAME' else ids | lits):
                    raise Usage('job: register.%s has no %s (outside comments%s)' % (kk, w, ' and literals' if w == 'NAME' else ''))
            if kk == 'alias' and kk in reg and 'KEY' not in ids | lits and 'NAME' not in ids:
                raise Usage('job: register.alias has neither KEY nor NAME (it must say what the alias stands for)')
    for what, text in [('handler.signature', h['signature']), ('replacement', job['replacement'])] + [
            ('subst.' + k, v) for k, v in su.items() if isinstance(v, str)] + [('subst.goto.' + k, v) for k, v in su['goto'].items()] + [
            ('register.' + k, reg[k]) for k in ('line', 'alias', 'signature') if reg and k in reg]:
        toks = frag(text, what)                         # (the proof after clang-format would fail on what it rewrites)
        if any(a.text == b.text == '>' and a.kind == b.kind == PUNCT for a, b in zip(toks, toks[1:])):
            raise Usage('job: %s has "> >", which clang-format writes ">>" (verify after formatting would fail): write ">>"' % what)
        if any(t.kind == DIRECTIVE for t in toks):      # (a #define there would reach the bodies after it)
            raise Usage('job: %s holds a preprocessor directive' % what)
        for t in toks:                                  # (a pragma there would reach what follows it, as a directive would)
            if t.kind == IDENT and t.text in ('__pragma', '_Pragma'):
                raise Usage('job: %s holds the pragma operator %s, which acts like a preprocessor directive' % (what, t.text))
        if what.endswith('signature') and _open_end(text):
            raise Usage('job: %s ends in a // comment: the "{" the tool writes after it would stand in the comment' % what)
    spelled = {}
    for rel in [job['source']['file'], h['file']] + list(h['files'].values()) + [
            x['file'] for x in (sc, reg) if x and x.get('file')] + [d for d in job.get('macros_from', []) if d != '.']:
        if not rel.isascii():                           # (the tool holds texts as Latin-1 bytes: it would write another name)
            raise Usage('job: the path "%s" has a character that is not ASCII' % rel.encode('ascii', 'backslashreplace').decode())
        if not rel or '\\' in rel or ':' in rel or rel.startswith('/') or '..' in rel.split('/') or posixpath.normpath(rel) != rel:
            raise Usage('job: the path "%s" must be relative to the tree, with "/", and in its shortest form (no "./", no "//")' % rel)
        for part in rel.split('/'):                     # names Windows takes for another file, or cannot hold
            if (part[-1:] in ('.', ' ') or part[:1] == ' ' or re.search(r'[<>"|?*\x00-\x1f]|~\d', part)
                    or re.fullmatch(r'con|prn|aux|nul|com\d|lpt\d|conin\$|conout\$', part, re.I)):
                raise Usage('job: the path "%s" has the part "%s", which Windows reads as another name (a "." or blank at '
                            'its end or start, a device name, a short name with "~", or a character it does not allow)' % (rel, part))
        if spelled.setdefault(rel.lower(), rel) != rel:
            raise Usage('job: "%s" and "%s" name one file in two spellings' % (spelled[rel.lower()], rel))
    return job


class Handler:
    """One extracted branch: b, name, file, sig (the head as text), keys, binds (the Locals it binds), sites,
    comments (the tokens of the comments that go above it)."""
    __slots__ = ('b', 'name', 'file', 'sig', 'keys', 'binds', 'sites', 'comments', 'new_line')


class Plan:
    """Everything apply writes and verify checks, worked out from the OLD tree and the job."""


def binding_text(loc, s):
    ops = ''.join(loc.ops)
    return '%s %s%s%s = %s.%s;' % (loc.ttext, ops, '' if ops.endswith('&') else '&', loc.name, s, loc.name)


def member_text(loc, mode):
    ops = ''.join(loc.ops)
    if mode == 'refs':
        return '%s %s%s%s;' % (loc.ttext, ops, '' if ops.endswith('&') else '&', loc.name)
    return '%s %s%s%s;' % (loc.ttext, ops, loc.name, ' = ' + loc.itext if loc.ikind == '=' else loc.itext)


def struct_members(src, name):
    """The data members of "struct name { ... };" at file level -> (index in toks of its first token, of
    its "}", of its ";", {member: (type texts, ops texts, init texts or None)}), or None without the struct."""
    found = [k for k in src.chunks() if k.kind == 'type' and k.name == name and not k.path]
    if not found:
        return None
    if len(found) > 1:
        raise Refuse('%s: %d definitions of %s' % (src.rel, len(found), name))
    k, c = found[0], src.code
    a = src.ci(k.tokens[0])
    o = next((j for j in range(a, a + len(k.tokens)) if c[j].text == '{'), None)
    if o is None or texts(c, a, o) != ['struct', name]:
        raise Refuse('%s:%d: %s is not a plain "struct %s {"' % (src.rel, k.line, name, name))
    e = _close(c, o, a + len(k.tokens))
    if e != a + len(k.tokens) - 2:
        raise Refuse('%s:%d: something stands between the "}" of %s and its ";"' % (src.rel, k.line, name))
    members = {}
    for st in parse_items(c, o + 1, e):
        d = parse_decl(c, st.a, st.b - 1, refs=True) if st.kind == 'simple' else None
        if d is None or not d.ok or len(d.ds) != 1 or d.specs or d.ds[0].ikind == '(' or d.ds[0].sfx != d.ds[0].name + 1:
            raise Refuse('%s: %s has something that is not one plain data member' % (_where(c[st.a]), name))
        dd = d.ds[0]
        members[c[dd.name].text] = (tuple(texts(c, d.tlo, d.thi)), tuple(texts(c, dd.lo, dd.name)),
                                    tuple(texts(c, *dd.init)) if dd.init else None, st)
    return src.full[a], src.full[e], src.full[e + 1], members


def _class_type(typ, ops):
    """True for an object (type and declarator texts) of a class whose constructor may do anything: not a
    pointer, not of built-in words, not std::string, bbRef<...> or bbVec<...> (what the dispatchers use)."""
    return ('*' not in ops and not all(x in _BUILTIN or x in _CV for x in typ)
            and tuple(typ[:3]) != ('std', '::', 'string') and tuple(typ[:1]) not in (('bbRef',), ('bbVec',)))


def _literal_init(init):
    """True if the initialiser (token texts) is made of literals; one with a user-defined suffix (5_tick, "x"_s,
    "x"s) is a call."""
    return all(t in _LITERAL_INIT or (re.match(r'[0-9.]', t) and T._STD_NUMBER.fullmatch(t))
               or (re.match(r'''[uUL8R]*["']''', t) and t[-1] in '"\'') for t in init)


def member_ok(loc, m, mode):
    """True if the struct member m can stand for the dispatcher's variable loc: a reference member in mode
    "refs", a value member with the variable's initialiser in mode "own"; a variable that is bound to the
    member already ("T &x = s.x;") only has to have its type."""
    typ, ops, init = m[0], m[1], m[2]
    base = loc.ops[:-1] if loc.ops[-1:] == ('&',) else loc.ops
    if typ != loc.type:
        return False
    if ops == base + ('&',):
        return init is None and (mode == 'refs' or loc.kind == 'bound')
    return ops == base and (loc.kind == 'bound' or (mode == 'own' and init == loc.init))


def _dangles(st):
    """True if an "else" right after the statement would belong to an if inside it."""
    if st.kind == 'if':
        return len(st.kids) == 1 or _dangles(st.kids[1])
    return st.kind in ('for', 'while', 'switch', 'label', 'case', 'default') and bool(st.kids) and _dangles(st.kids[0])


def _every(items):
    """The statements and every statement inside them."""
    for st in items:
        yield st
        yield from _every(st.kids)


def repl_problems(R, ch, first, follow, whole, keys=()):
    """Why the replacement cannot stand where the first extracted branch stood (whole: in place of the chain)
    without changing what the code around it means. follow: a branch that stays comes after it. It must be
    whole statements, with no goto label and no declaration at its top level; in a switch it starts with a
    case or default label, has a default label or case labels of exactly the extracted keys (keys: their
    values) and does not run into a branch that stays; in an else-if chain an "else" of a branch that stays
    must belong to its last if."""
    code = [t for t in frag(R, 'replacement') if t.kind != COMMENT]
    try:
        items = parse_items(code, 0, len(code))
    except Refuse as x:
        return ['the replacement is not a sequence of whole statements: %s' % x.args[0]]
    out, sw = [], ch.kind == 'switch' and not whole
    for st in _every(items):
        if st.kind == 'label':
            out.append('the replacement has the label "%s": a label in it would label what follows it, or be one of the '
                       'dispatcher' % code[st.a].text)
            break
    for st in items:                                    # (what follows it in the block would see the name)
        if st.kind == 'simple' and (st.opaque or read_decl(code, st.a, st.b - 1) != (None, None)):
            out.append('the replacement declares a name at its top level (or may), which the code after it would see: put the '
                       'declaration in the head of its if ("if (T x = ...; x)") or in a block')
            break
    if not sw and any(st.kind in _LABELS for st in items):
        out.append('the replacement has a case or default label outside a switch of its own')
    if any(st.kind in _LABELS and not any(st is x for x in items) for st in _stray(items, True, True)):
        out.append('the replacement has a case or default label inside a statement of its own that no switch of the replacement '
                   'owns: it would take keys of the switch around it')
    if sw:
        if items and items[0].kind not in _LABELS:
            out.append('the replacement stands among the cases of the switch and does not start with a case or default label')
        if follow and items and not _leaves_seq(items):
            out.append('the replacement can run off its end into the case after it, which stays (end it in break, return or '
                       'goto)')
        labs = [st for st in items if st.kind in _LABELS]
        got = {keyval(_literal(code, st.head[0], st.head[1], ()) or ('?', ' '.join(texts(code, *st.head)))) for st in labs
               if st.kind == 'case'}
        if not any(st.kind == 'default' for st in labs) and got != set(keys):
            out.append('the replacement stands among the cases of the switch, has no default label, and its case labels are not '
                       'exactly the keys the job extracts: a key without its label would reach no case or the wrong one '
                       '(give it "default:")')
    elif ch.kind == 'elseif' and not whole:
        if first.else_at is not None and len(items) != 1:
            out.append('the replacement stands after "else" and is %d statements: it must be one' % len(items))
        if follow:
            last = items[-1] if items else None
            while last is not None and last.kind == 'if' and len(last.kids) == 2 and last.kids[1].kind == 'if':
                last = last.kids[1]
            if last is None or last.kind != 'if' or len(last.kids) != 1 or _dangles(last.kids[0]):
                out.append('the replacement is followed by the "else" of a branch that stays, and it does not end in an if '
                           'without else whose own statement is closed (braced): that else would belong elsewhere')
    elif ch.kind == 'flat' and follow and not whole:   # (like a flat branch: the handler runs, and the chain is left)
        if len(items) != 1 or items[0].kind != 'if' or len(items[0].kids) != 1 or not _leaves(items[0].kids[0]):
            out.append('the replacement can run on into the tests after it, which stay: in a flat chain it must be one if '
                       'without else whose statement ends in break, return or goto on every path, like a branch')
    return out


def plan(tree, job):
    p = Plan()
    p.job, p.tree, P, p.notes = job, tree, [], []
    sj, hj, sc, su, reg = job['source'], job['handler'], job.get('scratch'), job['subst'], job.get('register')
    src = p.src = tree.src(sj['file'])
    if src is None:
        raise Refuse('no file %s in %s' % (sj['file'], tree.root))
    dirs = job.get('macros_from') or [src.rel.split('/')[0] if '/' in src.rel else '.']
    for d in dirs:
        if not os.path.isdir(os.path.join(tree.root, d)):
            raise Refuse('macros_from: no directory %s in %s' % (d, tree.root))
    macros = macro_table(tree, dirs)
    fn = p.fn = Fn(src, sj['function'], macros)
    c, F = fn.c, src.full
    if fn.chunk.path or '::' in fn.name:
        P.append('%s:%d: %s %s: a handler at file level would not see the names its bodies see there' % (
            src.rel, fn.chunk.line, fn.name, 'stands inside the namespace or class %s' % '::'.join(fn.chunk.path)
            if fn.chunk.path else 'is a member function'))
    if any(t.text == 'template' for t in fn.chunk.tokens[:fn.chunk.params[0]]):
        P.append('%s:%d: %s is a function template: its template parameters are names a handler at file level does not have'
                 % (src.rel, fn.chunk.line, fn.name))
    src_int, src_ext = set(), set()                     # what the file declares before the function: names a handler
    for k in _within(src.chunks()[:fn.chunk.index]):    # in another file has not, or not the same way
        if _using_dir(k) or (k.kind == 'using' and not any(t.text == '=' for t in k.tokens)):
            P.append('%s:%d: "%s" stands before %s: a handler in another file would not see those names, or other ones'
                     % (src.rel, k.line, ' '.join(t.text for t in k.tokens), fn.name))
        elif k.kind in ('function', 'prototype', 'variable', 'extern_decl', 'declaration', 'type_decl') and not k.internal:
            own, every = _decl_names(k)                 # (a type it defines is the file's own)
            src_int |= own
            src_ext |= every - own
        elif k.kind not in ('include', 'define', 'undef', 'directive', 'guard', 'pragma_once', 'conditional', 'empty'):
            src_int |= _decl_names(k)[1]
    for rel, toks in [(src.rel, src.code[:fn.lo])] + [(r, tree.src(r).code) for r in sorted(     # (its head too: "FP_FAST int f()")
            {job['handler']['file']} | set(job['handler']['files'].values()) | {x['file'] for x in (sc, reg) if x and x.get('file')})
            if tree.src(r) is not None]:
        for line, what in _pragmas(toks, macros)[:1]:
            P.append('%s:%d: %s%s: the handlers and the dispatcher could be compiled in another way (a pragma other than once, '
                     'warning, region, endregion, comment and message)' % (rel, line, what, ' before %s' % fn.name if rel == src.rel else ''))
    key = [t.text for t in frag(sj['key'], 'source.key') if t.kind != COMMENT]
    for x in key:
        if x in macros:
            P.append('source.key "%s" holds %s, a macro of the tree: the tool cannot read what the key expression is'
                     % (sj['key'], x))
            break
    R = job['replacement']
    Rcode = [t.text for t in frag(R, 'replacement') if t.kind != COMMENT]
    if Rcode and not job['replacement_placed']:         # (a second lookup would run the handler a second time)
        body = texts(c, fn.lo + 1, fn.hi)
        if any(body[j:j + len(Rcode)] == Rcode for j in range(len(body)) if body[j] == Rcode[0]):
            P.append('%s: %s holds the replacement text already (an earlier batch placed it?): a second lookup would run the '
                     'handlers again; a later batch gives replacement_placed' % (src.rel, fn.name))
    found = every = chains(fn, key, Rcode if job['replacement_placed'] and Rcode else None)
    if 'first_key' in sj:
        found = [ch for ch in found if next((b.keys[0][0] for b in ch.branches if b.keys), None) == sj['first_key']]
    if 'index' in sj:
        found = found[sj['index']:sj['index'] + 1]
    elif 'first_key' not in sj:                         # by default the chains that are not inside another one
        found = [ch for ch in found if not any(o.a <= ch.a and ch.b <= o.b for o in found if o is not ch)]
    if len(found) > 1 and 'first_key' in sj and 'index' not in sj:
        raise Refuse('%s: source.first_key "%s" matches %d chains of %s (lines %s): add source.index (0 = the first of '
                     'them)' % (src.rel, sj['first_key'], len(found), fn.name, ', '.join(str(ch.line) for ch in found)))
    if len(found) != 1:                                 # (every chain with the number source.index gives it, and its first key)
        firsts = ', '.join('%d: %s at line %d%s' % (n, next((keyshow(b.keys[0]) for b in ch.branches if b.keys), '(no key)'), ch.line,
                                                    ' (nested)' if any(o.a <= ch.a and ch.b <= o.b for o in every if o is not ch) else '')
                           for n, ch in enumerate(every))
        order = 'by source.index, each chain followed by the chains nested in it'
        if not found and every:
            raise Refuse('%s: %s has %d chains on the key "%s", and none is the one source.first_key / source.index ask for '
                         '(%s); the chains %s, with their first keys: %s' % (
                             src.rel, fn.name, len(every), sj['key'], ', '.join('%s %s' % (k, sj[k]) for k in ('first_key', 'index')
                                                                                if k in sj), order, firsts))
        raise Refuse('%s: %s has %d chains on the key "%s"%s' % (
            src.rel, fn.name, len(found), sj['key'], '' if not found else ' that are not nested in another one: choose with '
            'source.first_key or source.index; the chains %s, with their first keys: %s' % (order, firsts)))
    ch = p.chain = found[0]
    br = ch.branches
    P += ch.problems
    if ch.kind != 'switch' and loose_op(key):
        P.append('source.key "%s" holds "%s" at its top level, which binds less tightly than ==: a condition "%s == x" '
                 'is not (%s) == x; the key must be parenthesised, in the code and in the job'
                 % (sj['key'], loose_op(key), sj['key'], sj['key']))
    if not ch.braced:
        P.append('%s:%d: the chain is the unbraced sub-statement of an if, an else or a loop: taking it out, or putting the '
                 'scratch object before it, would change what that statement governs; put braces around the chain first'
                 % (src.rel, ch.line))
    inst = sc['instance'] if sc else None
    names, p.loops, bad = chain_scope(fn, ch, inst)
    P += bad
    p.names = names

    # which branches
    owners, spelled = defaultdict(list), defaultdict(list)  # by value (two spellings of one value are one key), by text
    for b in br:
        for k in b.keys + b.seen:
            for table, kk in ((owners, keyval(k)), (spelled, k[0])):
                if b not in table[kk]:
                    table[kk].append(b)
    P += key_problems(src.rel, ch)
    if job['branches'] == 'all':
        picks = [b for b in br if b.keys and not b.why]
    else:
        picks = []
        for k in job['branches']:
            if k not in spelled:                        # (a branch whose label spells it but is no key says why)
                why = next((w for b in br for w in b.why if '"%s"' % k in w), '')
                P.append('no branch of the chain has the key "%s"%s' % (k, ': ' + why if why else ''))
            picks += [b for b in spelled.get(k, ()) if b not in picks]
        picks.sort(key=lambda b: b.n)
    if not picks:
        P.append('no branch to extract%s' % ''.join('; line %d: %s' % (b.line, b.why[0]) for b in br if b.why and job['branches'] == 'all'))
    p.picks = picks
    X = [b.n for b in picks]
    for b in picks:
        if b.else_at is not None and F[b.ca] - b.fa != 1:
            P.append('%s:%d: a comment between "else" and "if" of the branch %s' % (src.rel, b.line, b.label()))
        for w in b.why:
            P.append('%s:%d: the branch %s is not extractable by key: %s; the job must leave it out' % (src.rel, b.line, b.label(), w))
        vals = [keyval(k) for k in b.keys]
        for n, k in enumerate(b.keys):
            if len(owners[vals[n]]) > 1:
                P.append('the key %s appears in %d branches (lines %s; keys are compared by value): a lookup would pick another '
                         'branch than the chain did' % (keyshow(k), len(owners[vals[n]]), ', '.join(str(o.line) for o in owners[vals[n]])))
            if vals[n] in vals[:n]:
                P.append('%s:%d: the branch %s has the key %s twice (in two spellings): it would be registered twice'
                         % (src.rel, b.line, b.label(), keyshow(k)))
    # where the lookup stands: where the first extracted branch stood, or it is a branch of the chain already
    anchor = None
    if job['replacement_placed']:
        want = Rcode
        hits = [b for b in br if b.n not in X and want and texts(c, b.ca, b.cb) == want]
        if len(hits) == 1:
            anchor = hits[0]
        else:
            P.append('replacement_placed: %d of the branches that stay are the replacement text, one expected' % len(hits))
        R = ''
    if job['branches'] == 'all':                        # (the lookup an earlier batch placed is no leftover)
        left = [b.label() for b in br if not b.default and b not in picks and b is not anchor]
        if left:
            p.notes.append('branches "all": %d branch%s not extractable by key stay%s: %s' % (
                len(left), 'es' * (len(left) != 1), 's' * (len(left) == 1), ', '.join(left)))
    if X and ch.kind != 'switch':
        # (a branch shaped like a placed lookup finds the new keys too, where it stands: the order is checked from it as well)
        froms = [None, anchor] + [b for b in br if b.n not in X and b is not anchor and _lookup_shaped(c, ch, b)]
        hit = []
        for s in froms[:1] + [s for s in froms[1:] if s is not None]:
            lo, hi = (min(X[0], s.n), max(X[-1], s.n)) if s else (X[0], X[-1])
            for b in br[lo:hi + 1]:
                if b.n not in X and b is not anchor and b is not s and b.why and not b.default and b not in hit:
                    hit.append(b)
                    P.append('%s:%d: the branch %s stays, its condition is not a pure key comparison, and it stands between %s and '
                             'an extracted branch: the order of the tests would change (the lookup is where the first extracted '
                             'branch stood, or the branch that replacement_placed names)' % (src.rel, b.line, b.label(), 'the lookup'
                             if s is None or s is anchor else 'the %s at line %d, which compares no key but uses the key '
                             'expression (a lookup an earlier batch placed? it finds the new keys too)'
                             % ('final else' if s.default else 'branch', s.line)))
        if not R and anchor is None and not job['replace_chain']:
            p.notes.append('no replacement: the tool does not know where the lookup stands and has not checked the order of the '
                           'tests against it (replacement_placed says where)')
    if (ch.kind == 'series' or (ch.kind == 'elseif' and len(br) == 1)) and not job['replacement_placed']:
        # (a series, also one if without else that a series left: nothing makes two lookups in its block exclusive, and
        # without replacement_placed the lookup of an earlier batch is no if of the series: any statement may be it)
        blk = block_at(fn, ch.a)
        for st in blk.kids if blk is not None else ():
            if ch.a <= st.a < ch.b:
                continue
            if st.kind in ('if', 'for', 'while', 'switch', 'do'):   # (judged by its head; an if that compares a key belongs
                ib = _ifbranch(fn, st, ch.key, None) if st.kind == 'if' else None     # to another chain on the key)
                hit = _uses_key(c, ch.key, *st.head) and not (ib and (ib.keys or ib.seen))
            else:                                       # (a replacement declares nothing at its top level)
                hit = _uses_key(c, ch.key, st.a, st.b) and not (st.kind == 'simple' and read_decl(c, st.a, st.b - 1) != (None, None))
            if hit:
                P.append('%s:%d: this statement is no branch of the chain, compares no key and uses the key expression: if it is the '
                         'lookup an earlier batch placed, it finds the new keys too, and a second lookup would run their handlers '
                         'twice (give replacement_placed; a statement that is no lookup can be kept out of the block of the chain '
                         'by braces around the chain)' % (src.rel, c[st.a].line))
    if job['replace_chain'] and len(X) != len(br):
        P.append('replace_chain: %d of the %d branches stay (%s)' % (
            len(br) - len(X), len(br), ', '.join(b.label() for b in br if b.n not in X)))
    if job['replace_chain'] and not R:
        p.notes.append('no replacement: replace_chain takes the whole chain away, and no code of %s looks up the registered keys '
                       'there' % fn.name)
    if ch.kind == 'switch' and job['replace_chain']:    # "switch (int v = f(); k)": the init statement goes with the switch
        hlo = ch.a + 2
        parts = _split(c, hlo, _close(c, ch.a + 1, ch.b), ';')
        want = ['if', '('] + texts(c, hlo, parts[-1][0]) if len(parts) > 1 else []
        if want and Rcode[:len(want)] != want:
            P.append('%s:%d: replace_chain takes the switch away and with it the init statement "%s" of its head: what it does would '
                     'be lost (a replacement that starts with "if (%s" keeps it)' % (src.rel, ch.line, ' '.join(want[2:-1]), ' '.join(want[2:])))

    # handler names and signature
    sig0 = [t for t in frag(hj['signature'], 'handler.signature') if t.kind != COMMENT]
    at = next(i for i, t in enumerate(sig0) if t.text == 'NAME')
    sigparams = {}                                      # name -> (type texts, texts of "*", "&" before the name, array suffix)
    if at + 1 >= len(sig0) or sig0[at + 1].text != '(':
        raise Usage('job: handler.signature: "(" expected after NAME')
    try:
        e, i = _close(sig0, at + 1, len(sig0)), at + 2
    except Refuse as x:
        raise Usage('job: handler.signature: %s' % x.args[0])
    while i < e:
        d = parse_decl(sig0, i, e, one=True)
        if d is None or not d.ok:
            raise Usage('job: handler.signature: cannot read the parameter that starts with "%s"' % sig0[i].text)
        for dd in d.ds:
            if dd.name is not None:
                sigparams[sig0[dd.name].text] = (texts(sig0, d.tlo, d.thi), texts(sig0, dd.lo, dd.name), texts(sig0, dd.name + 1, dd.sfx))
        i = d.next or e
    if e + 1 < len(sig0) or {'[', '__declspec', '__attribute__', 'noexcept', 'throw', 'extern'} & {t.text for t in sig0[:at]} or any(
            t.kind == STRING for t in sig0[:at]):
        P.append('handler.signature "%s" has something after its parameter list, an attribute or a linkage: the tool takes none of '
                 'them (noexcept, throw(), [[noreturn]], __declspec(nothrow), extern "C" change what a body that throws does)'
                 % hj['signature'])
    void = [t.text for t in sig0[_attrs(sig0, 0, at):at] if t.text not in _SPECIFIERS] == ['void']
    for n in hj['params']:
        if n not in sigparams:
            raise Usage('job: handler.params names "%s", which is no parameter of handler.signature' % n)
        if n not in names:
            P.append('handler.params names "%s", but %s has no parameter or local "%s" before the chain: in the bodies that '
                     'name means something else' % (n, fn.name, n))
        elif names[n].kind == 'inner' or (names[n].kind == 'unparsed' and names[n].owner is not None):
            P.append('handler.params names "%s", which %s declares inside the chain (%s): where the lookup stands, a "%s" is '
                     'not that variable' % (n, fn.name, names[n].why, n))
    if sc:
        if sc['param'] not in sigparams:
            raise Usage('job: scratch.param "%s" is no parameter of handler.signature' % sc['param'])
        if sigparams[sc['param']] != ([sc['struct']], ['&'], []):
            raise Usage('job: handler.signature must take the scratch object as "%s &%s"' % (sc['struct'], sc['param']))
    jtexts = [('handler.signature', hj['signature']), ('replacement', job['replacement'])] + [
        ('subst.' + k, su[k]) for k in ('end', 'break', 'return') if k in su] + [('subst.goto.' + k, v) for k, v in su['goto'].items()]
    for what, text in jtexts:                           # (a jump, a label or a declaration in it would stay unseen)
        hit = sorted({t.text for t in frag(text, what) if t.kind == IDENT} & set(macros))
        if hit:
            P.append('%s holds %s, a macro of the tree: the tool cannot read what it expands to' % (what, hit[0]))
    p.handlers = []
    used = {}
    for b in picks:
        if not b.keys:
            continue
        h = Handler()
        h.b, h.keys = b, b.keys
        k0 = b.keys[0][0]
        h.name = hj['names'].get(k0) or hj['prefix'] + pascal(k0)
        h.file = hj['files'].get(k0, hj['file'])
        if not re.fullmatch(r'[A-Za-z_]\w*', h.name) or h.name in KEYWORDS or (k0 not in hj['names'] and not pascal(k0)):
            P.append('the rule cannot name the key %s (it gives "%s"): give its name in handler.names' % (keyshow(b.keys[0]), h.name))
        elif h.name in used:
            P.append('the keys %s and %s both give the handler name %s: give one of them in handler.names'
                     % (keyshow(used[h.name].keys[0]), keyshow(b.keys[0]), h.name))
        used.setdefault(h.name, h)
        h.sig = fill(hj['signature'], NAME=h.name)
        p.handlers.append(h)
    firsts = {b.keys[0][0]: b for b in br if b.keys}    # the tables are looked up by the first key of a branch
    for table in ('names', 'files'):
        for k in hj[table]:
            if k not in firsts:                         # (a key of an earlier batch is no key of the chain any more: a note)
                other = next((b for b in br if any(x[0] == k for x in b.keys)), None)
                if other is None:
                    p.notes.append('handler.%s has the key "%s", which is no key of the chain: the entry has no effect' % (table, k))
                else:
                    P.append('handler.%s has the key "%s", a further key of the branch %s: the table is looked up by the first '
                             'key, %s' % (table, k, other.label(), keyshow(other.keys[0])))
    files = sorted({h.file for h in p.handlers})
    targets =set(files) | {x['file'] for x in (sc, reg) if x and x.get('file')}
    if src.rel in targets:
        P.append('the source file %s is also a target file' % src.rel)
    for rel in sorted(targets):
        parts = rel.split('/')
        under = next(('/'.join(parts[:n]) for n in range(1, len(parts)) if os.path.isfile(os.path.join(tree.root, *parts[:n]))), None)
        if under:
            P.append('the target file %s lies under %s, which is a file' % (rel, under))
    tnames = {}                                         # target file -> the names it declares at file level
    for rel in sorted(targets):                         # (the registration file names the handlers too)
        ts = tree.src(rel)
        if ts is not None:
            have = tnames[rel] = {n for k in _within(ts.chunks()) for n in _decl_names(k)[1]}
            for h in p.handlers:
                if h.name in have:
                    P.append('%s already declares %s%s' % (rel, h.name, '' if rel == h.file else ', the name of a handler that '
                                                           'goes to %s' % h.file))
            for n in sorted(n for n in have if n.startswith('operator')):
                P.append('%s declares %s at file level: an operator of a body or a registration line could mean that one there'
                         % (rel, n))
            for k in _within(ts.chunks()):
                if _using_dir(k):
                    P.append('%s:%d: the target file has "%s": the names it brings could capture what a handler or a registration '
                             'line names' % (rel, k.line, ' '.join(t.text for t in k.tokens)))

    # the bodies
    watch = set(names) | set(sigparams) | set(used) | ({inst} if inst else set())
    drops = [(d['line'], d.get('text')) for d in su['drop']]
    dropped = set()
    for b in br:
        b.info = analyse(fn, ch, b, names, watch, macros, drops if b in picks else ())
        if b in picks:
            dropped |= b.info.dropped
    for n, (line, text) in enumerate(drops):
        if n not in dropped:
            P.append('subst.drop: no statement%s starts at line %d of an extracted branch' % (' "%s"' % text if text else '', line))
    if ch.kind in ('flat', 'switch') and X:             # a branch that stays must not run into one that goes, nor into a
        looks = {b.n for b in br if b is anchor or (b.n not in X and _lookup_shaped(c, ch, b))}  # lookup (it finds the new keys)
        for b in br:
            if b.n in X or b.info.ends != 'falls through':
                continue
            into = ([b.n + 1] if b.n + 1 in set(X) | looks else []) if ch.kind == 'switch' else [n for n in sorted(set(X) | looks) if n > b.n]
            if into:
                P.append('%s:%d: the branch %s stays and does not end in break, return or goto: it falls through into %s' % (
                    src.rel, b.line, b.label(), 'the branch %s, which the job takes out' % br[into[0]].label() if into[0] in X else
                    'the branch at line %d, a lookup an earlier batch placed (or shaped like one), which finds the keys the job '
                    'registers' % br[into[0]].line))

    def count(text, what):
        """The number of statements a substitution text is; -1 for one statement that an "else" after it
        could belong to (an if or a loop: only an expression, a jump or a block can stand for a jump that
        is the unbraced body of an if)."""
        code = [t for t in frag(text, what) if t.kind != COMMENT]
        try:
            items = parse_items(code, 0, len(code))
        except Refuse as x:
            raise Usage('job: %s "%s" is not a sequence of statements: %s' % (what, text, x.args[0]))
        for st in _stray(items)[:1]:                    # (a break before its return would leave a loop of the body)
            P.append('%s "%s" has "%s", which no statement of the text owns: a jump would leave before the text ends, a label '
                     'would become one of the body' % (what, text, ' '.join(texts(code, st.a, st.b if not st.kids else st.kids[0].a))))
        if what != 'subst.end' or not void:             # it stands for a jump out of the chain: it must leave the handler
            if items and not _returns(items):
                P.append('%s "%s" does not end in a return on every path: the body would run on past the place of the jump '
                         '(%s)' % (what, text, 'a text for a jump must return' if what != 'subst.end'
                                   else 'the handler returns a value'))
        if what != 'subst.end':                         # a name it declares would be seen by what follows the jump
            for st in items:
                if st.kind == 'simple' and (st.opaque or read_decl(code, st.a, st.b - 1) != (None, None)):
                    P.append('%s "%s" declares a name at its top level: write it as one block, "{ ... }"' % (what, text))
                    break
        return -1 if len(items) == 1 and items[0].kind not in ('simple', 'block') + _JUMPS else len(items)
    counts = {'end': count(su.get('end', ''), 'subst.end')}
    for k in ('break', 'return'):
        if k in su:
            counts[k] = count(su[k], 'subst.' + k)
    for k, v in su['goto'].items():
        counts['goto', k] = count(v, 'subst.goto.' + k)
    for h in p.handlers:
        b, info = h.b, h.b.info
        for line, text in info.problems:
            P.append('%s:%d: the branch %s has %s' % (src.rel, line, b.label(), text))
        for line, what, after in info.dead:
            p.notes.append('line %d: "%s" follows a %s and is never reached; it stays as it is (subst.drop can drop it)' % (line, what, after))
        h.sites = info.sites
        for s in h.sites:
            if s.kind in ('final', 'end'):
                s.text = su.get('end', '')
            elif s.kind == 'drop':
                s.text = ''
            else:
                s.text = su['goto'].get(s.label) if s.kind == 'goto' else su.get(s.kind)
                n = counts.get(('goto', s.label) if s.kind == 'goto' else s.kind, 0)
                if not n:                               # (a text without a statement would only delete the jump)
                    none = 'no' if s.text is None else 'nothing in'
                    what = {'goto': '"goto %s;" (%s)' % (s.label, 'subst.goto has no "%s"' % s.label if s.text is None
                                                         else 'subst.goto.%s is empty' % s.label),
                            'return': '"return;" that ends %s (%s subst.return)' % (fn.name, none),
                            'break': 'a break that leaves the chain%s (%s subst.break)' % (
                                '' if ch.kind in ('flat', 'switch') else ' and with it %s' % (
                                    'the %s at line %d' % (p.loops[-1].kind, c[p.loops[-1].a].line) if p.loops else 'nothing'), none)}[s.kind]
                    P.append('%s:%d: the branch %s has %s' % (src.rel, s.line, b.label(), what))
                    s.text = ''
                elif s.bare and n != 1:
                    P.append('%s:%d: the branch %s has "%s" without braces under an if or a loop, and its substitution "%s" is '
                             '%s: %s (write the text as one block: "{ ... }")' % (
                                 src.rel, s.line, b.label(), ' '.join(texts(c, s.a, s.b)), s.text,
                                 *(('%d statements' % n, 'only the first would stay under that if or loop') if n > 1 else
                                   ('an if or a loop', 'an "else" after it would become its else'))))
        if not void and not counts['end'] and any(s.kind in ('final', 'end') for s in h.sites):
            P.append('%s:%d: the handler returns a value (handler.signature) and the branch %s can run off its end: give subst.end'
                     % (src.rel, b.line, b.label()))
        h.sites = [s for s in h.sites if not (s.kind == 'end' and not s.text)]
        cm = [t for t in src.toks[b.fl:b.fba] if t.kind == COMMENT]
        h.comments = cm
    ext_used = {}                                       # name of the source file -> the handlers that use it
    for h in p.handlers:                                # a macro only one side sees
        idents = set(h.b.info.idents)
        for s in h.sites:
            idents |= {t.text for t in frag(s.text or '', 'subst') if t.kind == IDENT}
        for rel in sorted({src.rel, h.file}):
            for n in sorted(idents & defined(tree, rel)):
                P.append('%s defines or undefines the macro %s, a name of the branch %s: the dispatcher and the handler in %s would '
                         'not see the same %s' % (rel, n, h.b.label(), h.file, n))
        # (a name of the target file's own would capture it there, also "::name" and "ns::name"; one the source file
        # declares before the dispatcher is another one there, or none, unless it stands free and means a variable of
        # the dispatcher: "::counter" never does)
        def names_in(x, lo, hi):
            ar = _arrows(x, lo, hi)                     # (a trailing return type names a type, no member)
            return [(x[i].text, x[i].text in names and _free(x, i, names, ar)) for i in range(lo, hi)
                    if x[i].kind == IDENT and not (i > 0 and x[i - 1].text in ('.', '->') and i - 1 not in ar)]
        used_names = names_in(c, h.b.ba, h.b.bb)
        for s in h.sites:
            fx = [t for t in frag(s.text or '', 'subst') if t.kind != COMMENT]
            used_names += names_in(fx, 0, len(fx))
        types = {x for n in h.b.info.mentions if n in names for x in names[n].type}
        free = {n for n, _ in used_names} | types
        other = {n for n, var in used_names if not var} | types
        for n in sorted(free & tnames.get(h.file, set()) - set(used)):
            P.append('%s declares %s at file level, a name the branch %s uses: in the handler there it would mean that one'
                     % (h.file, n, h.b.label()))
        for n in sorted(other & src_int):
            P.append('%s declares %s at file level before %s (static, const, a type, an alias or in an anonymous namespace), a name '
                     'the branch %s uses: the handler in %s cannot see that one, and a name it sees there would be another'
                     % (src.rel, n, fn.name, h.b.label(), h.file))
        for n in other & src_ext - src_int:
            ext_used.setdefault(n, []).append(h)
    for n, hs in sorted(ext_used.items()):
        who = 'the branch ' + hs[0].b.label() if len(hs) == 1 else '%d branches' % len(hs)
        p.notes.append('%s uses %s, which %s declares at file level before %s: %s must see that same declaration (a header), or '
                       'the name means another one there (an overload)' % (who, n, src.rel, fn.name, ', '.join(sorted({h.file for h in hs}))))
    if ch.kind == 'series' and len(br) > 1 and picks:
        for b in br:                                    # (a branch that stays counts too: the lookup runs once)
            for i in key_writes(c, ch.key, b.ba, b.bb):
                P.append('%s:%d: the branch %s assigns "%s", a part of it or a name in it: in a series of ifs a later if could '
                         'match too, a lookup runs one handler' % (src.rel, c[i].line, b.label(), ' '.join(ch.key)))
            for m in sorted({t.text for t in c[b.ba:b.bb] if t.kind == IDENT and t.text in macros}):
                if _reach({m}, macros) & _ASSIGN:
                    P.append('%s: the branch %s has the macro %s of the tree, whose body holds an assignment: it may assign "%s"'
                             % (src.rel, b.label(), m, ' '.join(ch.key)))
        p.notes.append('series of ifs: no body assigns "%s", a part of it or a name in it (the tool looked for =, ++ and --, also '
                       'in the macros of the tree); a call, a reference or another pointer that changes it is not seen' % ' '.join(ch.key))
    for n in hj['params']:                              # a parameter by value is a copy of the dispatcher's variable
        loc, plain = names.get(n), lambda ts: [x for x in ts if x != 'const']
        if loc is not None and (loc.kind == 'unparsed' or loc.d.ds[loc.k].sfx != loc.d.ds[loc.k].name + 1 or sigparams[n][2]
                                or loc.ops.count('*') != sigparams[n][1].count('*')):
            P.append('handler.params: %s is %s in %s, and "%s" in handler.signature: %s' % (
                n, 'declared in a statement the tool cannot read' if loc.kind == 'unparsed' else 'declared "%s %s%s%s"' % (
                    loc.ttext, ''.join(loc.ops), n, ''.join(texts(c, loc.d.ds[loc.k].name + 1, loc.d.ds[loc.k].sfx))), fn.name, ' '.join(sigparams[n][0] + sigparams[n][1] + [n] + sigparams[n][2]),
                'the tool cannot compare the two' if loc.kind == 'unparsed' else 'an array parameter is a pointer (sizeof, a copy), '
                'and another number of "*" is another type'))
            continue
        if loc is not None and loc.kind != 'unparsed' and plain(loc.type) != plain(sigparams[n][0]) and all(
                x in _BUILTIN for x in plain(loc.type) + plain(sigparams[n][0])):
            P.append('handler.params: %s is declared "%s" in %s and "%s" in handler.signature: two different built-in types, so the '
                     'handler would work on a converted copy (or not compile)' % (n, ' '.join(loc.type), fn.name, ' '.join(sigparams[n][0])))
        elif loc is not None and loc.kind != 'unparsed' and plain(loc.type) != plain(sigparams[n][0]):
            p.notes.append('handler.params: %s is declared "%s" in %s and "%s" in handler.signature: the tool does not know '
                           'whether these are one type (a const reference to another type is a copy)'
                           % (n, ' '.join(loc.type), fn.name, ' '.join(sigparams[n][0])))
        if '&' not in sigparams[n][1]:
            hits = [(h.b, i) for h in p.handlers for i in key_writes(c, [n], h.b.ba, h.b.bb, False)]
            for b, i in hits:
                P.append('%s:%d: the branch %s assigns %s, which handler.signature takes by value: the dispatcher\'s %s would '
                         'not change (take it by reference)' % (src.rel, c[i].line, b.label(), n, n))
            if not hits:
                p.notes.append('handler.params: %s is taken by value; no extracted body assigns it (the tool looked for =, ++ '
                               'and --), a call that changes it is not seen' % n)
    if not reg:
        p.notes.append('the job has no "register": no registration line is written or checked')
    for s in (s for h in p.handlers for s in h.sites if s.kind == 'break'):
        if ch.kind not in ('flat', 'switch'):
            p.notes.append('line %d: this break leaves %s of the dispatcher; its substitution "%s" must mean that' % (
                s.line, 'the %s at line %d' % (p.loops[-1].kind, c[p.loops[-1].a].line) if p.loops else 'nothing', s.text))
    for s in (s for h in p.handlers for s in h.sites if s.kind in ('return', 'goto') and s.text):
        bare = void and [t.text for t in frag(s.text) if t.kind != COMMENT] == ['return', ';']
        p.notes.append('line %d: this %s; its substitution "%s" must mean that%s' % (
            s.line, 'return ends %s' % fn.name if s.kind == 'return' else 'goto jumps to the label %s of %s' % (s.label, fn.name), s.text,
            ' (the handler is void: its "return;" tells %s nothing, which goes on after the lookup unless nothing follows it there)'
            % fn.name if bare else ''))

    # what the bodies mention
    used_in = defaultdict(set)                          # name -> the branches that mention it
    for b in br:
        for n in b.info.mentions:
            used_in[n].add(b.n)
    for h in p.handlers:                                # any other name of a substitution text must mean the same at each
        b = h.b                                         # site: the body may not declare it anywhere (conservative)
        free = set()
        for s in h.sites:
            fx = [t for t in frag(s.text or '', 'subst') if t.kind != COMMENT]
            free |= {t.text for j, t in enumerate(fx) if t.kind == IDENT and t.text not in KEYWORDS and t.text not in watch
                     and not (j and fx[j - 1].text in ('.', '->', '::'))}     # (also before "::": a type the body declares)
        if free:
            for n in sorted(free & analyse(fn, ch, b, names, watch | free, macros, drops).decl):
                P.append('%s:%d: a substitution text mentions %s, and the branch %s declares a %s of its own: the text would '
                         'mean another thing there' % (src.rel, b.line, n, b.label(), n))
            u = next((i for i in range(b.ba, b.bb) if c[i].text == 'using' and c[i + 1].text in ('namespace', 'enum')), None)
            if u is not None:                           # (it brings names nobody spells: one of them could be one of the text)
                P.append('%s:%d: the branch %s has "using %s", and a substitution text names %s: there it could mean a name that '
                         'brings' % (src.rel, c[u].line, b.label(), c[u + 1].text, ', '.join(sorted(free))))
    for h in p.handlers:
        b = h.b
        for s in h.sites:
            st = [t for t in frag(s.text or '', 'subst') if t.kind != COMMENT]
            for j, t in enumerate(st):
                if t.kind == IDENT and t.text in watch and _free(st, j, names):
                    used_in[t.text].add(b.n)
                    b.info.mentions.setdefault(t.text, s.a)
                    if t.text in b.info.decl:
                        P.append('%s:%d: the substitution "%s" mentions %s, and the branch %s declares a %s of its own'
                                 % (src.rel, s.line, s.text, t.text, b.label(), t.text))
    for b in br if ch.kind == 'switch' else ():        # a using-directive among the cases reaches the cases after it
        for st in b.stmts if not b.wrapped else ():
            if st.kind == 'simple' and texts(c, st.a, st.a + 2) in (['using', 'namespace'], ['using', 'enum']) and b.n + 1 < len(br) \
                    and (b.n in X or any(x > b.n for x in X)):
                P.append('%s:%d: "%s" stands among the cases of the switch: the cases after it see the names it brings, and the job '
                         'moves %s' % (src.rel, c[st.a].line, ' '.join(texts(c, st.a, st.b)), 'it' if b.n in X else 'one of them'))
    via = {b.n: _expand(b.info.idents & set(macros), macros) for b in br}   # (names a macro of a branch may use)
    for n, loc in names.items():                        # a name one branch declares for the branches after it
        users = used_in.get(n, set()) | {k for k, v in via.items() if n in v}
        if loc.owner in X and loc.kind != 'init' and users - set(X):
            P.append('%s:%d: the branch %s declares %s for the branches after it; the job takes it out, and the branch %s, '
                     'which uses %s, stays' % (src.rel, loc.line, br[loc.owner].label(), n, br[min(users - set(X))].label(), n))
    member_names = [n for n in names if n not in hj['params'] and n in used_in and n != inst]
    mode = sc['mode'] if sc else None
    have = None
    p.struct_at = None
    if sc and sc.get('file'):
        ss = tree.src(sc['file'])
        got = struct_members(ss, sc['struct']) if ss is not None else None
        if got:
            p.struct_at, have = got[:3], got[3]
    p.struct_old = have
    insts = names.get(inst) if inst else None
    inst_kind, at_inst = None, None
    if insts is not None:
        inst_kind = 'local' if insts.kind == 'plain' else 'param'
        shape = [sc['struct'], inst] + ([] if mode == 'own' else ['{'] + ' , '.join(have or ()).split() + ['}'])
        if insts.kind not in ('plain', 'param') or sc['struct'] not in insts.type:
            P.append('%s:%d: %s already has a variable %s that is not a %s' % (src.rel, insts.line, fn.name, inst, sc['struct']))
        elif inst_kind == 'local' and texts(c, insts.st.a, insts.st.b - 1) != shape:
            # (in mode "refs" the members are bound by position: the list is checked against the struct)
            P.append('%s:%d: the scratch object is not "%s;", as this tool writes it for mode "%s" and the members of %s'
                     % (src.rel, insts.line, ' '.join(shape), mode, sc['struct']))
        if inst_kind == 'local' and mode == 'refs':     # what the scratch object can refer to where it stands
            at_inst = scope(fn, insts.st.a, inst)[0]
    base, base_at = (insts.block, insts.st.a) if inst_kind == 'local' else (None, None)
    labels = fn.labels()
    cannot, members, adds = {}, [], []

    def calm(d, dd):
        """True for a declarator that runs no code of its own: no class object, a literal initialiser."""
        return dd.ikind != '(' and not _class_type(texts(c, d.tlo, d.thi), texts(c, dd.lo, dd.name)) and (
            dd.init is None or _literal_init(texts(c, *dd.init)))

    def quiet(st, skip=()):
        """True for a declaration that runs no code of its own (skip: numbers of declarators that do not count)."""
        d = read_decl(c, st.a, st.b - 1)[0] if st.kind == 'simple' else None
        return d is not None and not d.specs and all(calm(d, dd) for k, dd in enumerate(d.ds) if k not in skip)
    for n in member_names:
        loc = names[n]
        why, exists = loc.why, have is not None and n in have
        local_t = [x for j, x in enumerate(loc.type) if x in names and x not in KEYWORDS and x not in _BUILTIN
                   and (j == 0 or loc.type[j - 1] != '::')] if loc.kind != 'param' else []
        if not sc:
            why = 'the job has no scratch struct'
        elif local_t and not why:
            why = ('its type names %s, which %s declares itself: at file level (the struct, the handler) that name means '
                   'something else or nothing' % (local_t[0], fn.name))
        elif loc.kind == 'bound':
            if have is not None and not exists:
                why = '%s.%s is bound in %s but %s has no member %s' % (inst, n, fn.name, sc['struct'], n)
            elif exists and not member_ok(loc, have[n], mode):
                why = 'the member %s of %s has another type than the variable bound to it' % (n, sc['struct'])
        elif why:
            pass
        elif inst_kind == 'param':
            why = ('it is a variable of %s, which receives the scratch object as a parameter: as a member it would outlive '
                   'the call' % fn.name)
        elif mode == 'own':
            if loc.kind != 'plain':
                why = {'param': 'a parameter of %s' % fn.name, 'head': 'declared in the head of an enclosing statement'}[loc.kind] + \
                    ' (mode "refs" can carry it, or the handler receives it: handler.params)'
            elif '&' in loc.ops:
                why = 'a reference (mode "refs" can carry it)'
            elif loc.ikind == '(' or (loc.init and not _literal_init(loc.init)):
                why = 'its initialiser "%s" is not made of literals (mode "refs" can carry it)' % show(loc.itext, 40)
            elif exists:
                why = 'it is a plain local, and %s already has a member %s' % (sc['struct'], n)
            else:
                if base is None:
                    base, base_at = loc.block, loc.st.a
                between = [i for i in labels if base_at is not None and base_at < i < loc.st.a]
                if loc.block is not base or base is None:
                    why = 'declared in another block than the scratch object (mode "refs" can carry it)'
                elif inst_kind == 'local' and loc.st.a < insts.st.a:
                    why = 'declared before the scratch object'
                elif between:
                    why = ('the label "%s" (line %d) stands between the scratch object and its declaration: a goto to it would '
                           'initialise the variable again, the member only once (mode "refs" can carry it)'
                           % (c[between[0]].text, c[between[0]].line))
                elif _class_type(loc.type, loc.ops) and (
                        any(base_at < k.a < loc.st.a and not quiet(k) for k in base.kids)
                        or not all(calm(loc.d, dd) for dd in loc.d.ds[:loc.k])
                        # (the other declarators of the first member's own statement stay where they are, after "STRUCT s;")
                        or (inst_kind != 'local' and base_at < loc.st.a and not quiet(
                            next(k for k in base.kids if k.a == base_at), {m.k for m in members if m.st is not None and m.st.a == base_at}))):
                    why = ('its type %s is a class: its constructor would run where the scratch object is built (line %d), before '
                           'the statements in between or the declarators before it in its declaration (mode "refs" can carry it)'
                           % (loc.ttext, c[base_at].line))
        elif exists and not member_ok(loc, have[n], mode):
            why = 'the member %s of %s has another type than the variable' % (n, sc['struct'])
        elif at_inst is not None and not (n in at_inst and at_inst[n].kind == loc.kind and at_inst[n].st is loc.st
                                          and at_inst[n].line == loc.line):
            why = ('it is not visible where the scratch object %s is declared (line %d), which would have to refer to it: '
                   'give this chain a scratch.struct and a scratch.instance of its own' % (inst, insts.line))
        if why:
            cannot[n] = why
        else:
            members.append(loc)
            if loc.kind != 'bound' and not exists:
                adds.append(loc)
    p.members, p.adds, p.cannot = members, adds, cannot
    if adds and mode == 'own':                          # the locals become references: decltype of one would change
        for i in range(fn.lo, fn.hi):
            if c[i].text == 'decltype' and not any(b.ba <= i < b.bb for b in picks):
                P.append('%s:%d: %s uses decltype: in mode "own" its locals become references, and the decltype of one '
                         'would be another type (mode "refs" leaves them as they are)' % (src.rel, c[i].line, fn.name))
                break
    if sc and inst_kind is None:                        # the tool declares the scratch object: the name must be free
        for i in range(fn.a, fn.hi):                    # (also in the body of a macro the function uses)
            x = c[i].text
            if c[i].kind == IDENT and ((x == inst and c[i - 1].text not in ('.', '->', '::')) or (x in macros and inst in _expand({x}, macros))):
                P.append('%s:%d: %s already uses the name %s%s, which the scratch object would take' % (
                    src.rel, c[i].line, fn.name, inst, '' if x == inst else ' (in the macro %s)' % x))
                break
    ok = {loc.name for loc in members}
    for h in p.handlers:
        b, h.binds = h.b, []
        for n, i in sorted(b.info.mentions.items(), key=lambda kv: kv[1]):
            line = c[i].line if i < len(c) else b.line
            if n in hj['params'] or (n == inst and n in names and sc['param'] == inst):
                continue                                # (the scratch object itself: the handler's parameter is that object)
            if n == inst and n in names:
                P.append('%s:%d: the branch %s mentions %s, the scratch object, which the handler has as %s: the name would mean '
                         'something else there (give scratch.instance and scratch.param one name)' % (src.rel, line, b.label(), n, sc['param']))
            elif n in sigparams:
                P.append('%s:%d: the branch %s mentions %s, which is a parameter of the handler but is not in handler.params: '
                         'the handler would use its own %s' % (src.rel, line, b.label(), n, n))
            elif n in used:
                P.append('%s:%d: the branch %s mentions %s, the name of a handler' % (src.rel, line, b.label(), n))
            elif n in cannot:
                P.append('%s:%d: the branch %s mentions %s (declared at line %d), which no handler can get: %s'
                         % (src.rel, line, b.label(), n, names[n].line, cannot[n]))
            elif n in ok and n in b.info.top:
                P.append('%s:%d: the branch %s uses the %s of %s and also declares a %s at its top level'
                         % (src.rel, line, b.label(), n, fn.name, n))
        for n in sorted(b.info.top & (set(sigparams) | {loc.name for loc in members if loc.name in b.info.mentions})):
            if not (n in ok and n in b.info.mentions):  # (that case is reported above)
                P.append('%s:%d: the branch %s declares a %s at its top level, and the handler has a parameter %s'
                         % (src.rel, b.line, b.label(), n, n))
        h.binds = [loc for loc in members if loc.name in b.info.mentions]
    for n, why in cannot.items():
        if not any(n in h.b.info.mentions for h in p.handlers):
            p.notes.append('%s (line %d) is mentioned by branches that stay and is no scratch member: %s' % (n, names[n].line, why))
    if p.adds and not (sc and sc.get('file')):
        P.append('the bodies need a scratch struct, and the job names no scratch.file')
    p.make_struct = bool(sc and sc.get('file') and have is None)   # (also without members: the handlers take a STRUCT &)
    if sc and not sc.get('file') and have is None:
        p.notes.append('the job names no scratch.file: the struct %s is neither written nor checked' % sc['struct'])

    # the edits of the source file: [first token, end token, text] over toks (a fourth item: how splice treats the blanks)
    E = p.edits = []
    p.frame_comments = []
    if X:
        first, moved = br[X[0]], False
        follow = any(b.n > first.n and b.n not in X for b in br)
        xkeys = {keyval(k) for b in picks for k in b.keys}
        if R:
            P += repl_problems(R, ch, first, follow, job['replace_chain'], xkeys)
        elif ch.kind == 'switch' and anchor is None and not job['replace_chain']:
            p.notes.append('no replacement: the extracted keys of the switch go to its default, if it has one; the tool has not '
                           'checked that a lookup stands there')
        if R and ch.kind == 'elseif' and follow and not job['replace_chain']:
            # the else of a branch that stays belongs to the replacement's last if: what its heads declare is in scope there
            code = [t for t in frag(R, 'replacement') if t.kind != COMMENT]
            try:
                items = parse_items(code, 0, len(code))
            except Refuse:
                items = []                              # (repl_problems says what is wrong with it)
            heads = set()
            again = first.n == 0 and ch.init and len(items) == 1 and Rcode[:ch.init[1] - ch.init[0] + 3] == ['if', '('] + texts(
                c, *ch.init) + [';']
            for n, (s, _) in enumerate(_ladder(items[-1]) if items and items[-1].kind == 'if' else ()):
                for m, (a, e, how) in enumerate(head_parts(code, s)):
                    if again and n == m == 0:           # (the chain's own selector, repeated: the same declaration; only there)
                        continue
                    d, maybe = read_decl(code, a, e, how)
                    heads |= {code[dd.name].text for dd in d.ds if dd.name is not None} if d else maybe or set()
            later = _expand({c[j].text for b in br if b.n > first.n and b.n not in X for j in range(b.first(), b.cb)
                             if c[j].kind == IDENT and c[j - 1].text not in ('.', '->', '::')}, macros)   # (also through a macro)
            for n in sorted(heads & later):
                P.append('the replacement declares %s in the head of its if, and a branch that stays after it, in the else of that '
                         'if, uses %s: there it would mean the replacement\'s %s' % (n, n, n))
        if anchor is not None and ch.kind == 'switch' and not anchor.default and not xkeys <= {keyval(k) for k in anchor.keys}:
            P.append('replacement_placed: the lookup among the cases of the switch has no default label and no case label for '
                     '%s: those keys would reach no case (the first batch gives the lookup "default:")'
                     % ', '.join(keyshow(k) for b in picks for k in b.keys if keyval(k) not in {keyval(x) for x in anchor.keys}))
        if job['replace_chain']:
            a = min(ch.fa, br[0].fl)
            E.append([a, ch.fb, R])
            inside = set()
            for b in picks:
                inside.update(range(b.fl, b.fb))
            p.frame_comments = [t for i, t in enumerate(src.toks[a:ch.fb], a) if t.kind == COMMENT and i not in inside]
        elif ch.kind == 'elseif':
            rest = [b for b in br if b.n not in X]
            heir = first.n == 0 and not R and rest and not rest[0].default     # the next branch becomes the first
            for b in picks:
                if R and b is first:
                    if b.else_at is None:
                        E.append([b.fl, b.fb, R])
                    else:
                        if b.fl < b.fa:
                            E.append([b.fl, b.fa, ''])
                        E.append([F[b.ca], b.fb, R])
                else:
                    E.append([b.fl, b.fb, ''] + ['keep'] * bool(heir and b is first))
            if first.n == 0 and not R and rest:
                nxt = rest[0]
                if nxt.default:
                    P.append('the replacement is empty and only the final else of the chain would stay')
                else:
                    E.append([nxt.fa, nxt.fa + 1, '', 'both'])         # its "else"
                    if ch.init and nxt.init:
                        P.append('%s:%d: the branch %s would inherit the init statement of the chain, and it has one of its own'
                                 % (src.rel, nxt.line, nxt.label()))
                    elif ch.init:
                        E.append([F[nxt.cond[0]], F[nxt.cond[0]], src.text[c[ch.init[0]].start:c[ch.init[1] - 1].end] + '; '])
                        moved = True
        else:
            for b in picks:
                E.append([b.fl, b.fb, R if b is first else ''])
        if ch.init and first.n == 0 and not moved:      # the init statement goes with the first branch: where to?
            init = ' '.join(texts(c, *ch.init))
            d = parse_decl(c, *ch.init)
            mine = {n for n, loc in names.items() if loc.owner == 0 and loc.kind in ('init', 'unparsed')}
            want = ['if', '('] + texts(c, *ch.init) + [';']
            if R and Rcode[:len(want)] == want:         # the replacement starts with it: the else after it must be in its scope
                code = [t for t in frag(R, 'replacement') if t.kind != COMMENT]
                try:
                    one = len(parse_items(code, 0, len(code))) == 1
                except Refuse:
                    one = True                          # (repl_problems says what is wrong with it)
                if follow and not one:
                    P.append('the replacement starts with "if (%s;", and the "else" of the branch that stays after it would belong to a '
                             'later statement of the replacement, where %s is out of scope: the replacement must be that one if '
                             'statement' % (init, ', '.join(n for n, loc in names.items() if loc.kind == 'init') or 'it'))
            elif not R:
                P.append('the first branch goes and with it the init statement "%s", and nothing takes its place: what it '
                         'does would be lost (a replacement that starts with "if (%s;" keeps it)' % (init, init))
            elif any(mine & _expand({t.text for t in c[(b.cond or (b.ba, b.ba))[0]:b.cb] if t.kind == IDENT}, macros)
                     for b in br if b.n not in X):
                P.append('the first branch goes and with it the init statement "%s", which the branches that stay use: '
                         'the replacement must start with "if (%s;"' % (init, init))
            elif not (d is not None and d.ok and len(d.ds) == 1 and [c[d.ds[0].name].text] == ch.key):
                P.append('the first branch goes and with it the init statement "%s", which is more than the declaration of the '
                         'key "%s": the replacement must start with "if (%s;"' % (init, ' '.join(ch.key), init))
            else:
                p.notes.append('the init statement "%s" of the chain goes with its first branch; the replacement does not start '
                               'with "if (%s;" and has to evaluate it itself, once' % (init, init))

    # scratch: the struct and the dispatcher's side
    p.struct_order = list(have) if have is not None else []
    p.struct_order += [loc.name for loc in p.adds]
    if sc and (p.adds or inst_kind is None):           # (the handlers take the object: it is declared also without members)
        eol = src.eol
        if mode == 'own' and not p.adds:                # no member to put it beside: at the start of the function body
            at = F[fn.lo] + 1
            E.append([at, at, '%s %s;' % (sc['struct'], inst) + eol + src.indent(src.toks[at])])
        elif mode == 'own':
            by = {}
            for loc in p.adds:
                by.setdefault(id(loc.st), [loc.st, []])[1].append(loc)
            for n, (st, locs) in enumerate(sorted(by.values(), key=lambda x: x[0].a)):
                d, conv, pieces, run = locs[0].d, {loc.k: loc for loc in locs}, [], []
                headtext = src.text[c[st.a].start:c[d.thi - 1].end]
                for k, dd in enumerate(d.ds):
                    if k in conv:
                        if run:
                            pieces.append('%s %s;' % (headtext, ', '.join(run)))
                            run = []
                        pieces.append(binding_text(conv[k], inst))
                    else:
                        run.append(src.text[c[dd.lo].start:c[dd.hi - 1].end])
                if run:
                    pieces.append('%s %s;' % (headtext, ', '.join(run)))
                if n == 0 and inst_kind is None:
                    pieces.insert(0, '%s %s;' % (sc['struct'], inst))
                if F[st.b - 1] - F[st.a] != st.b - 1 - st.a:
                    P.append('%s:%d: a comment inside the declaration of %s' % (src.rel, c[st.a].line, locs[0].name))
                for line, lab in skipped(fn, locs[0].block, st.a):
                    P.append('%s:%d: the declaration of %s becomes "%s", and a jump to "%s" (line %d) would skip it, which a '
                             'reference or an initialised object does not allow (mode "refs" leaves the declaration as it is)'
                             % (src.rel, c[st.a].line, locs[0].name, " ".join(pieces), lab, line))
                E.append([F[st.a], F[st.b - 1] + 1, (eol + src.indent(c[st.a])).join(pieces)])
        else:
            for n in p.struct_order:
                if n not in names or names[n].kind in ('init', 'inner', 'unparsed'):
                    P.append('%s has a member %s, and %s has no such variable before the chain to bind it to' % (sc['struct'], n, fn.name))
            text = '%s %s{%s};' % (sc['struct'], inst, ', '.join(p.struct_order))
            if inst_kind == 'local':
                st = insts.st
                if len(insts.d.ds) != 1:
                    P.append('%s:%d: the scratch object %s is declared together with other variables' % (src.rel, insts.line, inst))
                E.append([F[st.a], F[st.b - 1] + 1, text])
            elif inst_kind is None:
                at = ch.fa if ch.kind in ('flat', 'switch') else min(ch.fa, br[0].fl)
                E.append([at, at, text + eol + src.indent(src.toks[at])])
                blk = block_at(fn, ch.a)
                for line, lab in (skipped(fn, blk, ch.a) if blk is not None else ()):
                    P.append('%s:%d: the scratch object "%s" would stand before the chain, and a jump to "%s" (line %d) would skip '
                             'it, which an initialised object does not allow: put braces around the chain first'
                             % (src.rel, ch.line, text, lab, line))
    # source.includes: lines the file does not have yet, after its last #include before the function. The edit
    # takes that #include and gives it back with the new lines behind it, so proof 2 sees every token.
    # (only an #include at file level counts: outside every #if block, namespace, extern "C" block and declaration)
    have_inc = [src.fi(k.tokens[0]) for k in src.chunks()[:fn.chunk.index]
                if k.kind == 'include' and not k.path and T.directive_name(k.tokens[0]) == 'include']
    add_inc = [x for x in sj['includes'] if re.sub(r'\s', '', x) not in {re.sub(r'\s', '', src.toks[i].text) for i in have_inc}]
    add_inc = [x for n, x in enumerate(add_inc) if x not in add_inc[:n]]
    if add_inc and not have_inc:
        P.append('%s: source.includes: the file has no #include before %s at file level (outside #if blocks, namespace and '
                 'extern "C" blocks and declarations) to put the lines after' % (src.rel, fn.name))
    elif add_inc:
        i = have_inc[-1]
        if i + 1 < len(src.toks) and src.toks[i + 1].start < src.toks[i].end:     # (a comment inside the directive line)
            P.append('%s:%d: source.includes: the #include after which the lines go has a comment inside it (take it out of '
                     'that line first)' % (src.rel, src.toks[i].line))
        else:
            E.append([i, i + 1, src.toks[i].text + src.eol + src.eol.join(add_inc)])
            p.notes.append('%s: after line %d (%s) the lines %s' % (src.rel, src.toks[i].line, src.toks[i].text, ', '.join(add_inc)))
    E.sort(key=lambda e: (e[0], e[1]))
    for x, y in zip(E, E[1:]):
        if y[0] < x[1]:
            P.append('internal: two edits of the source overlap (tokens %d-%d and %d-%d)' % (x[0], x[1], y[0], y[1]))

    # registration lines
    p.reglines = []
    if reg:
        uses = []                                       # (field, word, the key it stands for)
        for h in p.handlers:
            uses.append(('line', 'KEY', h.keys[0]))
            for k in h.keys[1:]:
                uses += [('alias', 'ALIAS', k), ('alias', 'KEY', h.keys[0])] if reg.get('alias') else [('line', 'KEY', k)]
        for field, word, k in uses:                     # a string key goes inside the quotes of the pattern, a constant outside
            want = k[1] == 'str'
            where = quoted(reg[field], word)
            if 'part' in where:
                P.append('register.%s has %s inside a string literal that is not exactly "%s" (raw, prefixed, with more text '
                         'or glued to another literal): the line would not register the key\'s value' % (field, word, word))
                break
            if where - {want}:
                P.append('register.%s writes %s %s a string literal, and the key %s is %s: the line would register %s'
                         % (field, word, 'outside' if want else 'inside', keyshow(k), 'a string literal' if want else 'a constant',
                            'something else than the key' if want else 'its spelling, not its value'))
                break
        for h in p.handlers:
            k0 = h.keys[0][0]
            p.reglines.append(fill(reg['line'], KEY=k0, NAME=h.name))
            for k in h.keys[1:]:
                p.reglines.append(fill(reg['alias'], ALIAS=k[0], KEY=k0, NAME=h.name) if reg.get('alias')
                                  else fill(reg['line'], KEY=k[0], NAME=h.name))
        for field in ('line', 'alias'):                 # each line must run, and let the lines after it run
            if not reg.get(field):
                continue
            code = [t for t in frag(fill(reg[field], KEY='k', ALIAS='a', NAME='n'), 'register.' + field) if t.kind != COMMENT]
            try:
                items = parse_items(code, 0, len(code))
            except Refuse as x:
                P.append('register.%s is not whole statements: %s' % (field, x.args[0]))
                continue
            inner = [(x, y) for _, _, x, y in _lambdas(code, 0, len(code))]
            bad = [t.text for i, t in enumerate(code) if t.kind == IDENT and t.text in set(_JUMPS) | {'throw', 'co_return'}
                   and not any(x < i < y for x, y in inner)]
            if not items or any(st.kind not in ('simple', 'block') or st.opaque for st in _every(items)) or bad:
                P.append('register.%s must be expression statements that run to their end (no if, loop, label or jump%s)'
                         % (field, ': it has "%s"' % bad[0] if bad else ''))
        for field in ('line', 'alias', 'signature'):    # (a macro may hide a jump, or capture a name)
            hit = sorted({t.text for t in frag(fill(reg.get(field, ''), KEY='k', ALIAS='a', NAME='n'), 'register.' + field)
                          if t.kind == IDENT} & set(macros))
            if hit:
                P.append('register.%s holds %s, a macro of the tree: the tool cannot read what it expands to' % (field, hit[0]))
        for n in sorted({t.text for line in p.reglines for t in frag(line) if t.kind == IDENT} & defined(tree, reg['file'])):
            P.append('%s defines or undefines the macro %s, which a registration line names' % (reg['file'], n))
        consts = {x[0].split('::')[0] for h in p.handlers for x in h.keys if named(x)}
        for n in sorted(consts & tnames.get(reg['file'], set())):
            P.append('%s declares %s at file level, a constant key that a registration line names: there it would mean that one'
                     % (reg['file'], n))
        for n in sorted(consts & (src_int | src_ext)):
            P.append('%s declares %s at file level before %s, a constant key that a registration line names: %s does not see that '
                     'declaration, and a %s it sees would be another' % (src.rel, n, fn.name, reg['file'], n))
        rs = tree.src(reg['file'])
        p.reg_chunk, fnd = None, []
        if rs is not None:
            fnd = [k for k in rs.chunks() if k.kind == 'function' and (
                k.name == reg['function'] or k.name.endswith('::' + reg['function']))]
            if len(fnd) > 1:
                P.append('%s has %d functions %s' % (reg['file'], len(fnd), reg['function']))
            elif fnd:
                p.reg_chunk = fnd[0]
                if fnd[0].path:
                    P.append('%s: the registration function %s stands inside a namespace block' % (reg['file'], reg['function']))
                k, rc = fnd[0], rs.code                 # lines appended at its end must run whenever the lines before them do
                a = rs.ci(k.tokens[0])
                o, e = a + k.body[0], a + k.body[1] - 1
                if e != rs.ci(k.tokens[-1]):
                    P.append('%s:%d: the registration function %s is a function-try-block (or something follows its body): the '
                             'lines appended at its end would not run' % (reg['file'], k.line, reg['function']))
                regnames = {h.name for h in p.handlers} | {x[0].split('::')[0] for h in p.handlers for x in h.keys if named(x)}
                for n in sorted(regnames & Fn(rs, reg['function']).declared()):
                    P.append('%s: the registration function %s declares %s, which a registration line names: the line would mean '
                             'that one' % (reg['file'], reg['function'], n))
                inner = [(x, y) for _, _, x, y in _lambdas(rc, o + 1, e)]
                for i in range(o + 1, e):
                    if rc[i].kind == IDENT and rc[i].text in ('return', 'goto', 'throw', 'co_return') and not any(x < i < y for x, y in inner):
                        P.append('%s:%d: the registration function %s has "%s": the lines the tool appends at its end might '
                                 'not run' % (reg['file'], rc[i].line, reg['function'], rc[i].text))
                        break
                for i in range(o + 1, e):               # (what the lines name must mean what it means at file level)
                    if rc[i].kind == IDENT and (rc[i].text in macros or (rc[i].text == 'using' and rc[i + 1].text in ('namespace', 'enum'))):
                        P.append('%s:%d: the registration function %s has %s: %s' % (
                            reg['file'], rc[i].line, reg['function'], '"using %s"' % rc[i + 1].text if rc[i].text == 'using' else
                            'the macro %s of the tree' % rc[i].text, 'the names it brings could capture what a registration line names'
                            if rc[i].text == 'using' else 'it may hide a return or a throw, and the lines appended at its end might not run'))
                        break
        if '::' in reg['function'] or (p.reg_chunk is not None and '::' in p.reg_chunk.name):
            P.append('%s: the registration function %s is a member of a class or namespace: a member of that name would capture '
                     'what a registration line names (take a function at file level)' % (reg['file'], reg['function']))
        if p.reg_chunk is None and not reg.get('signature') and not fnd:
            P.append('%s has no function %s, and the job has no register.signature to create it' % (reg['file'], reg['function']))
    if P:
        raise Refuse(*P)
    return p


# -------------------------------------------------------------------------------------------- writing

def _eol(text, eol):
    """A text of the job with the line ends of the file it goes into."""
    return text.replace('\r\n', '\n').replace('\n', eol)


def _open_end(text):
    """True if the text ends in a // comment or a directive whose line does not end in it."""
    toks = frag(text) if text.strip() else []
    return bool(toks) and (toks[-1].text.startswith('//') or toks[-1].kind == DIRECTIVE) and '\n' not in text[toks[-1].end:]


def splice(src, edits):
    """The text of src with the token edits [fa, fb, text] applied. Nothing may land on the line of a //
    comment or a directive: where a cut took the end of such a line (need), a line end is written before
    the next text."""
    toks, text, out, pos, last, need = src.toks, src.text, [], 0, 0, False

    def put(s):
        nonlocal need
        if need and s.strip(' \t'):
            if s.lstrip(' \t')[:1] not in ('\n', '\r'):
                out.append(src.eol)
            need = False
        out.append(s)

    for fa, fb, new, *how in edits:
        if fa == fb:
            a = e = toks[fa].start
        elif how == ['both']:                           # an "else" whose branches before it all go: with the blanks around it
            a, e = max(toks[fa - 1].end, pos), toks[fb].start
        elif new == '' and not how and fa > 0 and (not (toks[fa - 1].text.startswith('//') or toks[fa - 1].kind == DIRECTIVE)
                                                  or '\n' in text[toks[fb - 1].end:toks[fb].start if fb < len(toks) else len(text)]):
            a, e = max(toks[fa - 1].end, pos), toks[fb - 1].end  # with the blanks before it (a // comment keeps a line end)
        else:
            a, e = toks[fa].start, toks[fb - 1].end
        if a < pos:
            raise Refuse('internal: edits of %s overlap at offset %d' % (src.rel, a))
        put(text[pos:a])
        if fa > last:                                   # the last token that stays before this cut
            k = toks[fa - 1]
            need = (k.text.startswith('//') or k.kind == DIRECTIVE) and '\n' not in text[k.end:a]
        new = _eol(new, src.eol)
        put(new)
        if new.strip():
            need = _open_end(new)
        pos, last = e, fb
    put(text[pos:])
    return ''.join(out)


def handler_text(p, h):
    src, b = p.src, h.b
    toks, text, eol = src.toks, src.text, src.eol
    out = [cm.text.replace('\n', eol) + eol for cm in h.comments]
    out.append(h.sig + ' {' + eol)
    s = p.job['scratch']['param'] if p.job.get('scratch') else ''
    out += ['\t' + binding_text(loc, s) + eol for loc in h.binds]
    if b.wrapped:
        lo, hi = toks[b.fba - 1].end, toks[b.fbb].start
    elif b.fbb > b.fba:
        lo, hi = toks[b.fba].start, toks[b.fbb - 1].end
    else:
        lo = hi = 0
    body, pos, tail = [], lo, ''
    for st in h.sites:
        if st.kind == 'end':
            tail = '\t' + st.text + eol
            continue
        if st.text == '' and not toks[st.fa - 1].text.startswith('//'):
            a, e = toks[st.fa - 1].end, toks[st.fb - 1].end
        else:
            a, e = toks[st.fa].start, toks[st.fb - 1].end
        body += [text[pos:a], _eol(st.text, eol)]
        if st.text and _open_end(st.text) and text[e:hi].lstrip(' \t')[:1] not in ('\n', '\r'):
            body.append(eol)                            # (the text ends in a // comment: the line ends with it)
        pos = e
    body = (''.join(body) + text[pos:hi]).lstrip(' \t')
    if not b.wrapped:                                   # statements after a case label: with the blanks of their line
        body = (src.indent(toks[b.fba]) or '\t') + body if body else ''
    elif body.startswith(eol):
        body = body[len(eol):]
    elif body:
        body = '\t' + body
    body = body.rstrip(' \t')
    if body and not body.endswith('\n'):
        body += eol
    if tail:                                            # the appended statement stands like the last line of the body
        lines = [x for x in body.splitlines() if x.strip()]
        tail = re.match(r'[ \t]*', lines[-1]).group(0) + tail[1:] if lines else tail
    return ''.join(out) + body + tail + '}' + eol


def preamble(p, rel):
    """The lines a new file starts with: "#pragma once" in a header, then the include lines the job gives for
    what the file holds (scratch struct, handlers, registration function), each line once."""
    job = p.job
    sc, reg = job.get('scratch'), job.get('register')
    lines = ['#pragma once'] if os.path.splitext(rel)[1].lower() in ('.h', '.hh', '.hpp', '.hxx') else []
    for part, here in ((sc, sc and sc.get('file') == rel and p.make_struct), (job['handler'], any(h.file == rel for h in p.handlers)),
                       (reg, reg and reg['file'] == rel)):
        if here:
            lines += [x for x in part['includes'] if x not in lines]
    return lines


def render(p):
    """{relative path: bytes} of every file the extraction changes or creates. Sets p.created
    ({new file: the text it starts with})."""
    job, tree, src = p.job, p.tree, p.src
    sc, reg = job.get('scratch'), job.get('register')
    eol = src.eol
    out = {src.rel: splice(src, p.edits)}
    ins, base, p.created = defaultdict(list), {}, {}

    def old(rel):
        if rel not in base:
            base[rel] = tree.src(rel)
            if base[rel] is None:
                p.created[rel] = ''.join(x + eol for x in preamble(p, rel))
        return base[rel]

    def end(rel, s, text):
        """Appends text to the file (before the #endif of an include guard)."""
        if s is None:
            ins[rel].append((len(p.created[rel]), len(ins[rel]), text))
            return
        at, pre = len(s.text), '' if s.text.endswith('\n') or not s.text else s.eol
        if s.code and s.code[-1].kind == DIRECTIVE and T._guard(s.code) >= 0:
            at, pre = s.bol(s.code[-1]), ''
        ins[rel].append((at, len(ins[rel]), pre + text))

    def before_brace(rel, s, tok, lines):
        text = ''.join('\t' + x + s.eol for x in lines)
        ins[rel].append((s.bol(tok), len(ins[rel]), text if s.own_line(tok) else s.eol + text))

    if sc and (p.adds or p.make_struct):
        rel = sc['file']
        s = old(rel)
        lines = [member_text(loc, sc['mode']) for loc in p.adds]
        if p.struct_at:
            before_brace(rel, s, s.toks[p.struct_at[1]], lines)
        else:
            e = s.eol if s else eol
            end(rel, s, e + 'struct %s {%s' % (sc['struct'], e) + ''.join('\t' + x + e for x in lines) + '};' + e)
    for rel in sorted({h.file for h in p.handlers}):
        s = old(rel)
        e = s.eol if s else eol
        text = ''.join(e + handler_text(p, h).replace(eol, e) for h in p.handlers if h.file == rel)
        if reg and reg['file'] == rel and p.reg_chunk is not None:
            tok = s.toks[lead_start(s, s.fi(p.reg_chunk.tokens[0]))]
            ins[rel].append((s.bol(tok), len(ins[rel]), text.lstrip('\r\n') + e))
        else:
            end(rel, s, text)
    if reg and p.reglines:
        rel = reg['file']
        s = old(rel)
        if p.reg_chunk is not None:
            before_brace(rel, s, p.reg_chunk.tokens[p.reg_chunk.body[1] - 1], p.reglines)
        else:
            e = s.eol if s else eol
            end(rel, s, e + reg['signature'] + ' {' + e + ''.join('\t' + x + e for x in p.reglines) + '}' + e)
    for rel, items in ins.items():
        text = base[rel].text if base[rel] is not None else p.created[rel]
        for at, _, new in sorted(items, key=lambda x: (x[0], x[1]), reverse=True):
            text = text[:at] + new + text[at:]
        out[rel] = text if base[rel] is not None else text.lstrip('\r\n')
    return {rel: text.encode('latin-1') for rel, text in out.items()}


# ---------------------------------------------------------------------------------------------- proof

class Report:
    def __init__(self):
        self.fails = 0

    def fail(self, msg):
        self.fails += 1
        print('FAIL: ' + msg)

    def same(self, what, want, got):
        """True if the token lists are equal (kind and text, comments included); else says where not."""
        wk, gk = [T.key(t) for t in want], [T.key(t) for t in got]
        if wk == gk:
            return True
        self.fail('%s: not the expected tokens (OLD = expected, NEW = found)' % what)
        T.show_diff(want, wk, got, gk, 3, '      ')
        return False


def _shape(p, rep):
    """Proof 1: every cut is head + body + closing brace, and the chain is its branches plus its frame."""
    c, ch = p.fn.c, p.chain
    key = ch.key

    def pure(tx):
        """KEY == literal { || KEY == literal }, read again from the texts alone; parentheses may enclose the
        condition or a whole term."""
        if loose_op(key):
            return False
        parts, depth = [[]], 0
        for x in _unparen(tx):
            depth += (x in _OPEN) - (x in _CLOSE)
            if x == '||' and depth == 0:
                parts.append([])
            else:
                parts[-1].append(x)
        parts = [_unparen(part) for part in parts]
        k = len(key)
        return all(part[:k] == key and part[k:k + 1] == ['=='] and len(part) > k + 1 and all(
            re.match(r'[\w"\'$]|::$', x) or (x in '-+' and j == 0) for j, x in enumerate(part[k + 1:])) for part in parts)

    covered = set()
    for b in ch.branches:
        covered.update(range(b.first(), b.cb))
    for b in p.picks:
        head, tail = texts(c, b.first(), b.ba), texts(c, b.bb, b.cb)
        if ch.kind == 'switch':
            want, ok = [], True
            for lab in b.labels:
                want += texts(c, lab.a, lab.b)
                ok = ok and lab.kind == 'case' and texts(c, lab.a, lab.b)[0] == 'case' and texts(c, lab.a, lab.b)[-1] == ':'
            ok = ok and head == want + ['{'] * b.wrapped
        else:
            cond = texts(c, *b.cond)
            want = (['else'] if b.else_at is not None else []) + ['if', '('] + (
                texts(c, *b.init) + [';'] if b.init else []) + cond + [')'] + ['{'] * b.wrapped
            ok = head == want and pure(cond) and (not b.init or (b.n == 0 and ch.kind == 'elseif'))
        if not ok or tail != ['}'] * b.wrapped:
            rep.fail('internal: the cut of the branch %s (line %d) is not head + body + "}": %s ... %s'
                     % (b.label(), b.line, ' '.join(head), ' '.join(tail)))
    frame = [c[i].text for i in range(ch.a, ch.b) if i not in covered]
    want = {'flat': ['do', '{', '}', 'while', '(', '0', ')', ';'], 'switch': ['switch', '('] + ch.key + [')', '{', '}']}.get(ch.kind, [])
    if frame != want and not (ch.kind == 'flat' and frame == want[:5] + ['false'] + want[6:]):
        rep.fail('internal: the chain at line %d is more than its branches and its frame: %s' % (ch.line, ' '.join(frame)))


def prove(p, new):
    """Checks the tree new against the plan of the old tree. -> (Report, totals)."""
    job, src, rep = p.job, p.src, Report()
    sc, reg = job.get('scratch'), job.get('register')
    _shape(p, rep)

    # proof 2: the source file
    ns = new.src(src.rel)
    if ns is None:
        rep.fail('%s is missing in NEW' % src.rel)
    else:
        want, pos = [], 0
        for fa, fb, text, *_ in p.edits:
            want += src.toks[pos:fa] + frag(text, 'replacement')
            pos = fb
        want += src.toks[pos:]
        rep.same('%s (%s without the extracted branches, with the replacement)' % (src.rel, p.fn.name), want, ns.toks)

    runs = defaultdict(list)                            # file -> the token ranges of NEW that the extraction added
    olds = {}

    def target(rel):
        if rel not in olds:
            olds[rel] = p.tree.src(rel)
            ts = new.src(rel)
            if ts is None:
                rep.fail('%s is missing in NEW' % rel)
            elif olds[rel] is None:                     # a new file: it starts with the lines of the job
                want = frag('\n'.join(preamble(p, rel)), 'includes')
                rep.same('the first lines of the new file %s' % rel, want, ts.toks[:len(want)])
                runs[rel].append((0, len(want)))
        return new.src(rel)

    # proof 3: the handlers
    s = sc['param'] if sc else ''
    body_tokens = 0
    for h in p.handlers:
        b = h.b
        ts = target(h.file)
        if ts is None:
            continue
        found = [k for k in ts.chunks() if k.kind == 'function' and k.name == h.name]
        if len(found) != 1 or found[0].path:
            rep.fail('%s: %s' % (h.file, 'no handler %s' % h.name if not found else '%d functions %s' % (len(found), h.name)
                                 if len(found) > 1 else 'the handler %s stands inside a namespace block' % h.name))
            continue
        k = found[0]
        first, o, e = ts.fi(k.tokens[0]), ts.fi(k.tokens[k.body[0]]), ts.fi(k.tokens[-1])
        h.new_line = k.line
        a = first - len(h.comments)
        what = 'handler %s (%s:%d, branch %s of line %d)' % (h.name, h.file, k.line, b.label(), b.line)
        if a < 0:                                       # (the run below starts at the first token checked)
            rep.fail(what + ': the comments above it are not there')
            a = first
        else:
            rep.same(what + ', the comments above it', h.comments, ts.toks[a:first])
        rep.same(what + ', its head', frag(h.sig, 'handler.signature'), ts.toks[first:o])
        want = []
        for loc in h.binds:
            want += frag(binding_text(loc, s), 'binding')
        marks, pos = [], b.fba
        for st in h.sites:
            want += src.toks[pos:st.fa]
            marks.append((st, len(want)))
            want += frag(st.text, 'subst')
            pos = st.fb
        want += src.toks[pos:b.fbb]
        got = ts.toks[o + 1:e]
        if rep.same(what + ', its body', want, got):
            for st, n in marks:
                st.new_line = got[n].line if n < len(got) else ts.toks[e].line
        body_tokens += b.fbb - b.fba
        runs[h.file].append((a, e + 1))

    # proof 4: registration, struct, and nothing else in the target files
    if reg and p.reglines:
        rs = target(reg['file'])
        want = frag('\n'.join(p.reglines), 'register.line')
        if rs is not None:
            found = [k for k in rs.chunks() if k.kind == 'function' and (
                k.name == reg['function'] or k.name.endswith('::' + reg['function'])) and not k.path]
            if len(found) != 1:
                rep.fail('%s: %d functions %s at file level' % (reg['file'], len(found), reg['function']))
            else:
                k = found[0]                            # (e: the "}" of its body)
                first, e = rs.fi(k.tokens[0]), rs.fi(k.tokens[k.body[1] - 1])
                if p.reg_chunk is not None:
                    rep.same('the end of %s in %s (the registration lines)' % (reg['function'], reg['file']),
                             want, rs.toks[max(e - len(want), 0):e])
                    runs[reg['file']].append((max(e - len(want), 0), e))
                else:
                    rep.same('the new function %s in %s' % (reg['function'], reg['file']),
                             frag(reg['signature'] + ' {', 'register.signature') + want + frag('}'), rs.toks[first:e + 1])
                    runs[reg['file']].append((first, e + 1))
    struct = ss = None
    if sc and sc.get('file') and (p.adds or p.members or p.make_struct or p.tree.data(sc['file']) is not None
                                  or new.data(sc['file']) is not None):
        ss = target(sc['file'])                         # the job names the file: it is compared with OLD below in every
        if ss is not None:                              # case, also when this job adds no member
            runs[sc['file']] += []
    if ss is not None and (p.adds or p.members or p.make_struct):
        try:
            struct = struct_members(ss, sc['struct'])
        except Refuse as e:
            rep.fail(str(e))
        if struct is None:
            rep.fail('%s: no struct %s at file level' % (sc['file'], sc['struct']))
        else:
            a, _, semi, mem = struct
            if p.struct_old is not None and list(mem) != p.struct_order:
                # (in mode "refs" the scratch object binds its members by position)
                rep.fail('%s: the members of %s are not those of OLD followed by the new ones, in this order: %s (found: %s)'
                         % (sc['file'], sc['struct'], ' '.join(p.struct_order), ' '.join(mem)))
            if p.make_struct:
                want = frag('struct %s {' % sc['struct']) + [t for loc in p.adds for t in frag(member_text(loc, sc['mode']))] + frag('};')
                rep.same('the new struct %s in %s' % (sc['struct'], sc['file']), want, ss.toks[a:semi + 1])
                runs[sc['file']].append((a, semi + 1))
            for loc in p.adds:
                if loc.name not in mem:
                    rep.fail('%s: %s has no member %s' % (sc['file'], sc['struct'], loc.name))
                elif p.struct_old is not None:
                    st = mem[loc.name][3]
                    x, y = ss.full[st.a], ss.full[st.b - 1] + 1
                    rep.same('the member %s of %s' % (loc.name, sc['struct']), frag(member_text(loc, sc['mode'])), ss.toks[x:y])
                    runs[sc['file']].append((x, y))
            for loc in p.members:
                if loc.name not in mem:
                    rep.fail('%s: %s has no member %s, which the handlers bind' % (sc['file'], sc['struct'], loc.name))
                elif not member_ok(loc, mem[loc.name], sc['mode']):
                    rep.fail('%s: the member %s of %s has not the type and initialiser of the variable %s of %s (line %d)'
                             % (sc['file'], loc.name, sc['struct'], loc.name, p.fn.name, loc.line))
    for rel in sorted(({job['handler']['file']} | set(job['handler']['files'].values())) - set(runs)):
        o, n = p.tree.src(rel), new.src(rel)            # a handler file the job names and no handler uses: unchanged
        if (o is None) != (n is None):
            rep.fail('%s, a handler file of the job that gets no handler, %s in NEW' % (rel, 'is missing' if n is None else 'is new'))
        elif o is not None:
            rep.same('%s (a handler file of the job that gets no handler)' % rel, o.toks, n.toks)
    for rel, rr in sorted(runs.items()):
        ts, rr, pos, rest = new.src(rel), sorted(rr), 0, []
        for a, b in rr:
            if a < pos:
                rep.fail('%s: two pieces the extraction added overlap (tokens %d-%d)' % (rel, a, b))
            rest += ts.toks[pos:a]
            pos = max(pos, b)
        rest += ts.toks[pos:]
        rep.same('%s without the handlers, the registration lines and the scratch members' % rel,
                 olds[rel].toks if olds.get(rel) is not None else [], rest)
    exp = render(p)                                     # and each piece stands where apply puts it (not after a #define)
    for rel in sorted(runs):
        if rel in exp and new.src(rel) is not None:
            rep.same('%s as apply writes it (where the handlers, the struct and the registration lines stand)' % rel,
                     Src(rel, exp[rel]).toks, new.src(rel).toks)
    return rep, body_tokens


def report(p, rep, body_tokens, verb, files=()):
    job, src, ch, fn = p.job, p.src, p.chain, p.fn
    sc = job.get('scratch')
    print('%s: %s, %s chain of %s on "%s" at line %d: %d branches, %d extracted, %d stay%s' % (
        verb, src.rel, ch.kind, fn.name, ' '.join(ch.key), ch.line, len(ch.branches), len(p.picks),
        len(ch.branches) - len(p.picks), ' (%s)' % ', '.join(b.label() for b in ch.branches if b not in p.picks)
        if 0 < len(ch.branches) - len(p.picks) <= 8 else ''))
    if sc and p.members:
        print('scratch: struct %s (%s), mode %s: %d members used by this chain, %d new: %s' % (
            sc['struct'], sc.get('file', 'no file'), sc['mode'], len(p.members), len(p.adds),
            ' '.join(member_text(loc, sc['mode']) for loc in p.adds) or '-'))
    counts = defaultdict(int)
    for n, h in enumerate(p.handlers, 1):
        b = h.b
        print('branch %d: %s   old %s:%d-%d -> %s  %s%s' % (
            n, b.label(), src.rel, b.line, b.last, h.name, h.file, ':%d' % h.new_line if getattr(h, 'new_line', 0) else ''))
        print('    binds: %s' % (', '.join(loc.name for loc in h.binds) or '-'))
        for st in h.sites:
            counts[st.kind] += 1
            was = {'final': 'the break that ends the branch', 'break': 'break;', 'goto': 'goto %s;' % st.label, 'return': 'return;',
                   'drop': ' '.join(texts(fn.c, st.a, st.b)), 'end': 'the end of the body'}[st.kind]
            print('    %-6s old line %d%s: %s -> %s' % (st.kind, st.line, ', new line %d' % st.new_line if st.new_line else '',
                                                       was, '"%s"' % st.text if st.text else 'dropped' if st.b > st.a else 'nothing'))
    for t in p.frame_comments:
        print('comment dropped with the chain statement, line %d: %s' % (t.line, show(t.text)))
    for note in p.notes:
        print('note: ' + note)
    subs = ', '.join('%d %s' % (counts[k], k) for k in ('final', 'end', 'break', 'goto', 'return', 'drop') if counts[k]) or 'none'
    lines = sum(h.b.last - h.b.line + 1 for h in p.handlers)
    print('totals: %d branches, %d keys, %d old lines, %d body tokens, %d bindings, substitutions: %s; files: %s' % (
        len(p.handlers), sum(len(h.keys) for h in p.handlers), lines, body_tokens, sum(len(h.binds) for h in p.handlers), subs,
        ', '.join(sorted({h.file for h in p.handlers}))))
    if rep.fails:
        print('EXTRACT: FAILED (%d check%s failed; %s of %s)' % (rep.fails, 's' * (rep.fails != 1), fn.name, src.rel))
        return 1
    if files:
        print('%s: %s' % ('would write' if verb.endswith('--dry-run') else 'writes',
                          ', '.join(rel + ' (new)' * (rel in p.created) for rel in sorted(files))))
    print('EXTRACT: PROVEN %d branches of %s (%s): %d body tokens identical apart from %d listed substitutions, %d bindings'
          % (len(p.handlers), fn.name, src.rel, body_tokens, sum(counts.values()), sum(len(h.binds) for h in p.handlers)))
    return 0


# ------------------------------------------------------------------------------------------- commands

def refused(e, what):
    for msg in e.args:
        print('REFUSED: ' + msg)
    print('EXTRACT: FAILED (refused, %d problem%s; %s)' % (len(e.args), 's' * (len(e.args) != 1), what))
    return 1


def cmd_apply(a):
    job = load_job(a.job)
    if not os.path.isdir(a.root):
        raise Usage('no such directory: ' + a.root)
    old = Tree(a.root)
    try:
        p = plan(old, job)
        files = render(p)
        rep, n = prove(p, Tree(a.root, files))
    except Refuse as e:
        return refused(e, 'nothing written')
    top, real = os.path.realpath(a.root), {}
    for rel in files:                                   # (the job check refuses such paths; nothing may ever leave the tree)
        path = os.path.normcase(os.path.realpath(os.path.join(top, rel)))
        if not path.startswith(os.path.normcase(top) + os.sep):
            raise Usage('the path "%s" leaves the tree %s' % (rel, a.root))
        if real.setdefault(path, rel) != rel:           # (nor may one write overwrite another)
            raise Usage('the paths "%s" and "%s" name one file' % (real[path], rel))
    if not rep.fails and not a.dry_run:                 # (written before the verdict: a failed write is no "PROVEN")
        _write(a.root, old, files)
    code = report(p, rep, n, 'apply --dry-run' if a.dry_run else 'apply', files)
    if code:
        print('nothing written')
    return code


def _write(root, old, files):
    """Every file is written beside its place first (under a new name no other file has), then moved there; if
    that fails, what was moved is put back and the directories it made are removed."""
    tmps, done, undone, made = [], [], [], []
    try:
        for rel, data in files.items():
            path = os.path.join(root, rel)
            d = os.path.dirname(path)
            new = []
            while d and not os.path.exists(d):
                new.append(d)
                d = os.path.dirname(d)
            for d in reversed(new):
                os.mkdir(d)
                made.append(d)
            fd, tmp = tempfile.mkstemp(suffix='.extract_tmp', prefix=os.path.basename(path) + '.', dir=os.path.dirname(path))
            tmps.append(tmp)
            with os.fdopen(fd, 'wb') as f:
                f.write(data)
        for rel, tmp in zip(files, tmps):
            path = os.path.join(root, rel)
            before = old.data(rel)
            os.replace(tmp, path)
            done.append((rel, path, before))
    except OSError as e:
        for rel, path, before in reversed(done):
            try:
                if before is None:
                    os.remove(path)
                else:
                    with open(path, 'wb') as f:
                        f.write(before)
            except OSError:
                undone.append(rel)
        for tmp in tmps:
            if os.path.exists(tmp):
                try:
                    os.remove(tmp)
                except OSError:
                    undone.append(os.path.relpath(tmp, root).replace(os.sep, '/'))
        for d in reversed(made):
            try:
                os.rmdir(d)
            except OSError:
                undone.append(os.path.relpath(d, root).replace(os.sep, '/') + '/')
        raise Usage('cannot write the result (%s); %s' % (e, 'these files could not be put back as they were: %s'
                                                         % ', '.join(undone) if undone else 'the tree is as it was'))


def cmd_verify(a):
    job = load_job(a.job)
    for d in (a.old, a.new):
        if not os.path.isdir(d):
            raise Usage('no such directory: ' + d)
    try:
        p = plan(Tree(a.old), job)
    except Refuse as e:
        return refused(e, 'the job cannot be done on OLD')
    try:
        rep, n = prove(p, Tree(a.new))
    except Refuse as e:
        return refused(e, 'NEW cannot be read')
    return report(p, rep, n, 'verify')


def cmd_survey(a):
    if not os.path.isfile(a.file):
        raise Usage('no such file: ' + a.file)
    with open(a.file, 'rb') as f:
        src = Src(os.path.basename(a.file), f.read())
    try:
        fn = Fn(src, a.function)
        key = [t.text for t in frag(l1(a.key), 'KEYEXPR') if t.kind != COMMENT] if a.key else None
        found = chains(fn, key)
        if key is None:                                 # without a key: only what looks like a dispatch
            found = [ch for ch in found if ch.kind == 'switch' or sum(1 for b in ch.branches if b.keys) > 1]
        for n, ch in enumerate(found):
            survey(fn, ch, n)
    except Refuse as e:
        for msg in e.args:
            print('REFUSED: ' + msg)
        return 1
    print('SURVEY: %d chain%s in %s of %s' % (len(found), 's' * (len(found) != 1), fn.name, src.rel))
    return 0


def survey(fn, ch, n):
    c = fn.c
    names, loops, bad = chain_scope(fn, ch)
    owners = defaultdict(list)
    for b in ch.branches:
        for k in b.keys + b.seen:
            if b not in owners[keyval(k)]:
                owners[keyval(k)].append(b)
    print('chain %d: %s on "%s", lines %d-%d, %d branches%s%s' % (
        n, ch.kind, ' '.join(ch.key), ch.line, c[ch.b - 1].line, len(ch.branches),
        ', inside the %s' % ' / '.join('%s at line %d' % (s.kind, c[s.a].line) for s in loops) if loops else '',
        ', init "%s"' % ' '.join(texts(c, *ch.init)) if ch.init else ''))
    for msg in ch.problems + bad + key_problems(fn.src.rel, ch) + ['the chain is the unbraced sub-statement of an if, an else or a loop'] * (not ch.braced):
        print('  PROBLEM %s' % msg)
    covered, every = 0, defaultdict(int)
    for b in ch.branches:
        info = analyse(fn, ch, b, names, set(names))
        covered += b.cb - b.first()
        loc = sorted(info.mentions, key=lambda x: names[x].order)
        for x in loc:
            every[x] += 1
        jumps = defaultdict(int)
        for s in info.sites:
            if s.kind in ('break', 'goto', 'return'):
                jumps['goto %s' % s.label if s.kind == 'goto' else s.kind] += 1
        print('  #%-3d lines %5d-%-5d %4d lines %6d tokens  %s' % (
            b.n, b.line, b.last, b.last - b.line + 1, b.bb - b.ba, b.label()))
        print('       ends in %s%s; uses: %s' % (
            info.ends, ''.join(', %d x %s out of the chain' % (v, k) for k, v in sorted(jumps.items())), ' '.join(
                x + {'param': '(param)', 'head': '(head)', 'init': '(selector)', 'unparsed': '(?)', 'bound': '(bound)',
                     'inner': '(chain)'}.get(names[x].kind, '') for x in loc) or '-'))
        lookup = _lookup_shaped(c, ch, b)
        if lookup:                                      # (replacement_placed finds it by its text)
            print('       note: it compares no key but uses the key expression: the lookup an earlier batch placed? It stays')
        bad = ['not extractable by key: ' + w for w in b.why if not lookup] + ['line %d: %s' % x for x in info.problems]
        if ch.kind == 'series' and len(ch.branches) > 1:
            bad += ['line %d: it assigns the key or a part of it: the next if of the series could match too' % c[i].line
                    for i in key_writes(c, ch.key, b.ba, b.bb)]
        bad += ['the key %s is also in the branch at line %d (keys are compared by value)' % (keyshow(k), o.line)
                for k in b.keys + b.seen for o in owners[keyval(k)] if o is not b]
        bad += ['uses %s (line %d): %s' % (x, names[x].line, names[x].why) for x in loc if names[x].why and not lookup]
        for msg in bad:
            print('       PROBLEM %s' % msg)
        for line, what, after in info.dead:
            print('       note: line %d: "%s" follows a %s and is never reached (subst.drop can drop it)' % (line, what, after))
    frame = ch.b - ch.a - covered
    print('  accounted: %d branches, %d tokens in branches + %d of the chain\'s frame = %d tokens of the statement' % (
        len(ch.branches), covered, frame, ch.b - ch.a))
    print('  variables the branches use (branches): %s' % (' '.join(
        '%s(%d)' % (x, every[x]) for x in sorted(every, key=lambda x: names[x].order)) or '-'))


# ---------------------------------------------------------------------------------------------- analyse

def _binding(c, st, inst, members):
    """The member that the top-level statement st binds ("T &x = inst.x;" with the member's type), or None."""
    x = texts(c, st.a, st.b)
    if st.kind != 'simple' or len(x) < 8 or x[-7:-5] != ['&', x[-2]] or x[-5:-2] != ['=', inst, '.'] or x[-1] != ';':
        return None
    return x[-2] if x[-2] in members and tuple(x[:-7]) == members[x[-2]][0] else None


def _first_mentions(fn, inst, watch, body):
    """For the statements body of fn (its top level without the binding lines): {name: code index of its first
    free mention} for the names of watch, in the order analyse() reads a body (shadowing included), the names of
    watch that the body declares somewhere (another variable there), and the variables of fn ({name: Local})."""
    c, F = fn.c, fn.src.full
    names = scope(fn, fn.hi, inst)[0]
    b = Branch()
    b.n, b.ba, b.bb, b.cb, b.stmts = 0, body[0].a if body else fn.hi, fn.hi, fn.hi + 1, body
    b.fa, b.fb, b.fbb, b.line, b.last = F[fn.lo], F[fn.hi] + 1, F[fn.hi], c[fn.lo].line, c[fn.hi].line
    ch = Chain('elseif', [], fn.lo, fn.hi + 1)
    ch.branches = [b]
    info = analyse(fn, ch, b, names, set(watch))
    return info.mentions, info.decl, names


def _writes_first(fn, names, body, m, x):
    """True if the first free mention c[m] of x in the statements body is an unconditional write: the target
    of a plain assignment "x = ..." that is a statement of the top level, or the init statement of a for loop
    there, and that mentions x nowhere else. Anything else is a read: a write inside an if, a loop body, a
    switch, a block, a ternary, a short-circuit operand or a lambda; a mention inside a lambda; a compound
    assignment, ++ or --; a reference or address that is taken; a call that gets x."""
    c = fn.c
    top = next(st for st in body if st.a <= m < st.b)
    if top.kind == 'simple':
        lo, hi = top.a, top.b - 1
    else:
        hp = head_parts(c, top) if top.kind == 'for' else []
        lo, hi = hp[0][:2] if len(hp) >= 3 else (-1, -1)
    arrows = _arrows(c, body[0].a, fn.hi)
    return lo == m and hi > m + 1 and c[m + 1].text == '=' and not any(
        c[j].kind == IDENT and c[j].text == x and _free(c, j, names, arrows) for j in range(m + 1, hi))


class _Read(Exception):
    pass


def _carried_read(fn, names, body, x, shadowed):
    """The code index of the first mention of x in the statements body that may see the value the handler was
    given (no write before it on some path), or None. For the report only, not for the verdict: a write is a
    plain assignment statement or for-init "x = ..." that mentions x nowhere else (anything else that mentions
    x, a lambda, a call, a reference, reads it); a branch of an if writes only if both do (or the other one
    leaves), a loop body or a case may not run. If the body declares a variable x somewhere (shadowed), the
    first mention."""
    c = fn.c
    arrows = _arrows(c, body[0].a, fn.hi) if body else set()

    def ments(lo, hi):
        return [j for j in range(lo, hi) if c[j].kind == IDENT and c[j].text == x and _free(c, j, names, arrows)]
    if shadowed:
        m = ments(body[0].a, fn.hi) if body else []
        return m[0] if m else None

    def expr(lo, hi, w):
        m = [] if w else ments(lo, hi)
        if m:
            raise _Read(m[0])
        return w

    def simple(lo, hi, w):
        m = ments(lo, hi)
        return True if m == [lo] and lo + 1 < hi and c[lo + 1].text == '=' else expr(lo, hi, w)

    def seq(items, w):
        for st in items:
            w = one(st, w)
        return w

    def one(st, w):
        k = st.kind
        hp = head_parts(c, st) if st.head and k != 'case' else []
        if k == 'simple':
            return simple(st.a, st.b - 1, w)
        if k == 'block':
            return seq(st.kids, w)
        if k == 'if':
            for lo, hi, _ in hp:
                w = expr(lo, hi, w)
            outs = [one(kid, w) or _leaves(kid) for kid in st.kids]
            return all(outs + [w] * (len(outs) == 1))
        if k == 'for' and len(hp) >= 3:                 # (a continue reaches the increment and the do's condition
            w = expr(hp[1][0], hp[1][1], simple(hp[0][0], hp[0][1], w))   # with less written: the state before the body)
            one(st.kids[0], w)
            for lo, hi, _ in hp[2:]:
                expr(lo, hi, w)
            return w
        if k in ('for', 'while', 'switch', 'catch'):
            for lo, hi, _ in hp:
                w = expr(lo, hi, w)
            kids = st.kids[0].kids if k == 'switch' and st.kids[0].kind == 'block' else st.kids
            wk = w
            for kid in kids:                            # (a case label starts again from the head's state)
                wk = w if kid.kind in _LABELS else one(kid, wk)
            return w
        if k == 'do':
            one(st.kids[0], w)
            expr(st.head[0], st.head[1], w)
            return w
        if k == 'return':
            expr(st.a, st.b, w)
        if k in _JUMPS:
            return True
        if k == 'try':
            for kid in st.kids:
                one(kid, w)
            return w
        return seq(st.kids, w)                          # (a label)
    try:
        seq(body, False)
    except _Read as e:
        return e.args[0]
    return None


def _line_span(src, a, b, what):
    """The text range of the whole lines of src that hold the code tokens [a, b), which must be alone there."""
    text = src.text
    lo, hi = text.rfind('\n', 0, src.code[a].start) + 1, text.find('\n', src.code[b - 1].end)
    hi = len(text) if hi < 0 else hi + 1
    if text[lo:src.code[a].start].strip() or text[src.code[b - 1].end:hi].strip():
        raise Refuse('%s:%d: something else stands on the line of %s' % (src.rel, src.code[a].line, what))
    return lo, hi


def cmd_analyse(a):
    tree, struct = Tree(a.root), a.struct
    if not os.path.isfile(os.path.join(a.root, a.file)):
        raise Usage('no such file: ' + a.file)
    try:
        return analyse_scratch(tree, a.file, a.function, struct, a.write)
    except Refuse as e:
        return refused(e, 'nothing written')


_LOOPS = ('for', 'while', 'do')


def _ancestors(fn, j):
    """The statements of fn that hold the code index j, outermost first (the body of fn first)."""
    out = [fn.block]
    while True:
        kid = next((k for k in out[-1].kids if k.a <= j < k.b), None)
        if kid is None:
            return out
        out.append(kid)


def _own_continue(items):
    """True if the statements hold a continue of the loop around them (not one of a loop inside them)."""
    return any(st.kind == 'continue' or (st.kind not in _LOOPS and _own_continue(st.kids)) for st in items)


def _one_call(fn, passes):
    """'' if the hook calls at the code indices passes run at most once per call of the dispatcher fn, else why
    they may not. Once: fn has no goto; a call stands in no loop, or in one loop, with only ifs and blocks between
    the two, one of those blocks ending in break or return, and no continue of that loop; two calls stand in the
    two parts of an if."""
    c = fn.c
    if not passes:
        return 'it does not pass the scratch object'
    if any(st.kind in ('goto', 'label') for st in _every(fn.stmts)):
        return 'it has a goto'
    paths = [_ancestors(fn, p) for p in passes]
    for p, path in zip(passes, paths):
        loops = [n for n, st in enumerate(path) if st.kind in _LOOPS]
        inner = path[loops[0] + 1:-1] if loops else []
        if loops and (len(loops) > 1 or any(st.kind not in ('block', 'if') for st in inner) or _own_continue(path[loops[0]].kids)
                      or not any(st.kind == 'block' and st.kids and st.kids[-1].kind in ('break', 'return') for st in inner)):
            return 'the hook call at line %d stands in a loop that may run it again' % c[p].line
    for n, a in enumerate(paths):
        for m, b in enumerate(paths[:n]):
            k = 0
            while k < min(len(a), len(b)) and a[k] is b[k]:
                k += 1
            if a[k - 1].kind != 'if' or k == len(a) or k == len(b):
                return 'the hook calls at lines %d and %d may both run' % (c[passes[m]].line, c[passes[n]].line)
    return ''


def _no_effect(loc):
    """True if the declaration of the local loc does nothing but give it its first value: literals after "=", or
    no initialiser for a std::string, bbRef or bbVec (a built-in type would stay unset, another class may do
    anything)."""
    if loc.init is None:
        return '*' not in loc.ops and not all(x in _BUILTIN or x in _CV for x in loc.type) and not _class_type(loc.type, loc.ops)
    return loc.ikind == '=' and _literal_init(loc.init)


def _struct_span(src, a, b):
    """The text range of the lines of a struct definition (code tokens [a, b)) with the comment lines right above
    it, and the blank line after it if a blank line stands before them too."""
    text = src.text
    lo, hi = _line_span(src, a, b, 'the struct')
    while lo:
        prev = text.rfind('\n', 0, lo - 1) + 1
        if not text[prev:lo].strip().startswith('//'):
            break
        lo = prev
    before = text[text.rfind('\n', 0, lo - 1) + 1:lo] if lo else 'x'
    end = text.find('\n', hi)
    after = text[hi:len(text) if end < 0 else end + 1]
    if not before.strip() and after and not after.strip():
        hi += len(after)
    return lo, hi


def analyse_scratch(tree, file, function, struct, write):
    """The analysis of M32 (ARCHITECTURE.md 7.3); see ANALYSE in the module docstring."""
    rels = []
    for base, sub, files in os.walk(os.path.join(tree.root, 'src')):
        sub[:] = sorted(x for x in sub if x[:1] != '.')
        rels += [os.path.relpath(os.path.join(base, f), tree.root).replace(os.sep, '/') for f in sorted(files)
                 if os.path.splitext(f)[1].lower() in T.SOURCE_EXT]
    rels = [r for r in rels if struct.encode('latin-1') in tree.data(r)]
    macros = macro_table(tree, ['src']) if os.path.isdir(os.path.join(tree.root, 'src')) else {}
    defs = [(r, d) for r in rels for d in [struct_members(tree.src(r), struct)] if d]
    if len(defs) != 1:
        raise Refuse('%d definitions of struct %s under src' % (len(defs), struct))
    srel, sdef = defs[0]
    members = sdef[3]
    refs = [x for x, m in members.items() if m[1]]
    if refs and (len(refs) != len(members) or any(m[1] != ('&',) or m[2] is not None for m in members.values())):
        raise Refuse('%s: %s has members that are no plain values (%s) and members that are no plain references: '
                     'one of the modes "own" and "refs" is analysed' % (srel, struct, ', '.join(refs)))
    mode = 'refs' if refs else 'own'
    problems = []

    def no_macros(fn):
        problems.extend('%s: the macro %s, which the tool does not read' % (_where(t), t.text)
                        for t in fn.c[fn.lo:fn.hi] if t.kind == IDENT and t.text in macros)
    # the dispatcher: its scratch object, its binding lines or the locals the object refers to, what it mentions besides
    dfn = Fn(tree.src(file), function, macros)
    no_macros(dfn)
    c = dfn.c
    dbinds, locs, fixed = {}, {}, {}                    # fixed: {member: why its declaration stays in the dispatcher}
    if mode == 'own':
        decl = [st for st in dfn.stmts if st.kind == 'simple' and len(texts(c, st.a, st.b)) == 3 and c[st.a].text == struct]
        if len(decl) != 1:
            raise Refuse('%s: %s declares %d objects "%s name;" at the top level of its body (one is analysed)'
                         % (file, function, len(decl), struct))
        decl = decl[0]
        inst = c[decl.a + 1].text
        dbinds = {x: st for st in dfn.stmts for x in [_binding(c, st, inst, members)] if x}
        skip = [(st.a, st.b) for st in list(dbinds.values()) + [decl]]
    else:
        decl = [st for st in _every(dfn.stmts) if st.kind == 'simple' and st.b - st.a >= 5 and c[st.a].text == struct
                and c[st.a + 1].kind == IDENT and c[st.a + 2].text == '{' and _close(c, st.a + 2, st.b) == st.b - 2]
        if len(decl) != 1:
            raise Refuse('%s: %s declares %d objects "%s name{...};" (one is analysed)' % (file, function, len(decl), struct))
        decl = decl[0]
        inst = c[decl.a + 1].text
        if texts(c, decl.a + 3, decl.b - 2) != [t for x in members for t in (',', x)][1:]:
            raise Refuse('%s:%d: the list of "%s %s{...}" is not the members of %s in their order'
                         % (file, c[decl.a].line, struct, inst, struct))
        names = scope(dfn, decl.a)[0]
        plain = {x: names[x] for x in members if x in names and names[x].kind == 'plain'}
        for x in members:
            loc = names.get(x)
            if x not in plain:
                fixed[x] = ('not a local of the dispatcher' if loc is None else 'a parameter of the dispatcher' if loc.kind == 'param'
                            else 'declared in the head of a statement' if loc.kind == 'head' else 'declared where the tool cannot read it')
            elif loc.why:
                fixed[x] = loc.why
            elif not _no_effect(loc):
                fixed[x] = ('its initialiser "%s" may have an effect' % show(loc.itext, 40) if loc.init is not None
                            else 'declared without an initialiser')
            else:
                locs[x] = loc
        skip = [(decl.a, decl.b)] + [(loc.d.ds[loc.k].name, loc.d.ds[loc.k].name + 1) for loc in plain.values()]
    keep, passes = {}, []
    for j in range(dfn.lo + 1, dfn.hi):
        t = c[j]
        if t.kind != IDENT or any(a <= j < b for a, b in skip) or not _free(c, j, {}):
            continue
        if t.text == inst:
            if c[j + 1].text == '.' and c[j + 2].text in members:
                keep.setdefault(c[j + 2].text, 'the dispatcher %s (%s:%d)' % (function, file, t.line))
            else:
                passes.append(j)
        elif t.text in (dbinds if mode == 'own' else members):
            keep.setdefault(t.text, 'the dispatcher %s (%s:%d)' % (function, file, t.line))
    loop = _one_call(dfn, passes)                       # '' for a single-branch dispatcher
    # the handlers: every function under src that takes "STRUCT &"
    handlers, uses = [], defaultdict(list)              # uses: {member: [(handler, kind, where)]}
    for rel in rels:
        src = tree.src(rel)
        for k in src.chunks():
            p = [t.text for t in k.tokens[k.params[0]:k.params[1]]] if k.kind == 'function' else []
            at = next((n for n in range(len(p) - 2) if p[n:n + 2] == [struct, '&'] and _name(p[n + 2])), None)
            if at is None:
                continue
            fn = Fn(src, k.name, macros)
            no_macros(fn)
            hc, P, binds = fn.c, p[at + 2], {}
            for st in fn.stmts:
                x = _binding(hc, st, P, members)
                if x is not None and x not in binds:
                    binds[x] = st
            body = [st for st in fn.stmts if all(st is not b for b in binds.values())]
            problems.extend('%s: %s mentions its scratch parameter %s outside its binding lines' % (
                _where(hc[j]), fn.name, P) for st in body for j in range(st.a, st.b)
                if hc[j].kind == IDENT and hc[j].text == P and _free(hc, j, {}))
            mentions, declared, names = _first_mentions(fn, P, binds, body)
            handlers.append((fn, binds))
            for x in binds:                             # (a name bound and never mentioned is written first, vacuously)
                ok = x not in mentions or _writes_first(fn, names, body, mentions[x], x)
                r = None if ok else _carried_read(fn, names, body, x, x in declared)
                uses[x].append((fn.name, ok, '%s:%d' % (rel, hc[mentions[x]].line) if x in mentions else rel,
                                None if r is None else '%s:%d' % (rel, hc[r].line)))
    if problems:
        raise Refuse(*problems)
    # the verdict per member
    private, carried = [], 0
    print('analyse %s: %d members (%s, mode %s), dispatcher %s in %s, %d handlers in %d files' % (
        struct, len(members), srel, mode, function, file, len(handlers), len({h[0].src.rel for h in handlers})))
    print('  the dispatcher %s; passes %s at line %s' % (
        'binds ' + (' '.join(dbinds) or 'nothing') if mode == 'own' else 'declares %s at line %d' % (inst, c[decl.a].line),
        inst, ', '.join(str(c[j].line) for j in passes) or '(nowhere)'))
    print('  rule: %s' % ('a loop dispatcher (%s): private if every handler writes it first' % loop if loop else
                          'a single-branch dispatcher (it runs one handler per scratch object): private if the dispatcher '
                          'does not use it, since the handler starts from its first value'))
    for x in members:
        reads = ['%s (%s)' % (h, r) for h, _, _, r in uses[x] if r]
        conds = ['%s (%s)' % (h, w) for h, ok, w, r in uses[x] if not ok and not r] if loop else []
        why = (['used by ' + keep[x]] if x in keep else []) + ([fixed[x]] if x in fixed else [])
        if why or (loop and (reads or conds)):
            carried += bool(reads)
            print('  kept     %s: %s' % (x, '; '.join(
                why + (['may read the value it is given: ' + ', '.join(reads)] if reads else [])
                + (['writes it on every path before reading it, but not first at the top level: ' + ', '.join(conds)] if conds else []))))
            continue
        private.append(x)
        hs = ', '.join(u[0] for u in uses[x])
        print('  private  %s: %s' % (x, ('%d handler%s write%s it first (%s)' % (
            len(uses[x]), 's' * (len(uses[x]) != 1), 's' * (len(uses[x]) == 1), hs) if loop else
            'the dispatcher does not use it; %d handler%s bind%s it (%s)' % (
                len(uses[x]), 's' * (len(uses[x]) != 1), 's' * (len(uses[x]) == 1), hs)) if uses[x] else 'no handler binds it'))
    edits = defaultdict(list)                           # {rel: [(start, end, text)]}
    empty = write and private and len(private) == len(members)
    if write and private:
        ssrc, dsrc = tree.src(srel), dfn.src
        for x in private:
            mst = members[x][3]
            if mode == 'own':
                text = ssrc.text[ssrc.code[mst.a].start:ssrc.code[mst.b - 1].end]
            else:
                loc = locs[x]
                text = '%s %s%s%s;' % (loc.ttext, ''.join(loc.ops), x, ' = ' + loc.itext if loc.init is not None else '')
            for fn, binds in handlers:
                if x in binds:
                    st = binds[x]
                    edits[fn.src.rel].append((fn.c[st.a].start, fn.c[st.b - 1].end, text))
            if x in dbinds:
                edits[file].append(_line_span(dsrc, dbinds[x].a, dbinds[x].b, 'the binding of ' + x) + ('',))
            if not empty:
                edits[srel].append(_line_span(ssrc, mst.a, mst.b, 'the member ' + x) + ('',))
        if mode == 'refs':                              # the declarations of the locals and the list of the scratch object
            groups = {}
            for x in private:
                groups.setdefault(id(locs[x].st), (locs[x].st, locs[x].d, set()))[2].add(locs[x].k)
            for st, d, gone in groups.values():
                if len(gone) == len(d.ds):
                    edits[file].append(_line_span(dsrc, st.a, st.b, 'the declaration of ' + c[d.ds[0].name].text) + ('',))
                    continue
                a, b = d.ds[0].lo, d.ds[-1].hi
                if any(t.kind == COMMENT for t in dsrc.toks[dsrc.full[a]:dsrc.full[b - 1]]):
                    raise Refuse('%s:%d: a comment stands in the declaration of %s, which would lose it'
                                 % (file, c[st.a].line, ', '.join(c[d.ds[k].name].text for k in sorted(gone))))
                edits[file].append((c[a].start, c[b - 1].end, ', '.join(
                    dsrc.text[c[dd.lo].start:c[dd.hi - 1].end] for k, dd in enumerate(d.ds) if k not in gone)))
            if empty:
                edits[file].append(_line_span(dsrc, decl.a, decl.b, 'the scratch object') + ('',))
            else:
                edits[file].append((c[decl.a + 2].end, c[decl.b - 2].start, ', '.join(x for x in members if x not in private)))
        if empty:                                       # no member left: the struct, the scratch object, the parameter go
            a0 = ssrc.ci(ssrc.toks[sdef[0]])
            edits[srel].append(_struct_span(ssrc, a0, ssrc.ci(ssrc.toks[sdef[2]]) + 1) + ('',))
            if mode == 'own':
                edits[file].append(_line_span(dsrc, decl.a, decl.b, 'the scratch object') + ('',))
            for j in passes:
                if c[j - 1].text != ',' or c[j + 1].text not in (')', ','):
                    raise Refuse('%s:%d: the scratch object %s is passed otherwise than as an argument after another one'
                                 % (file, c[j].line, inst))
                edits[file].append((c[j - 1].start, c[j].end, ''))
            for rel in rels:
                k = tree.src(rel).code
                for j, t in enumerate(k):
                    if t.kind != IDENT or t.text != struct or (rel == srel and j == a0 + 1) or (rel == file and j == decl.a):
                        continue
                    if k[j - 1].text != ',' or k[j + 1].text != '&' or k[j + 2].kind != IDENT or k[j + 3].text not in (')', ','):
                        raise Refuse('%s:%d: %s stands there otherwise than as a parameter "%s &name" after another one'
                                     % (rel, t.line, struct, struct))
                    edits[rel].append((k[j - 1].start, k[j + 2].end, ''))
        files = {}
        for rel, ed in edits.items():
            out = tree.src(rel).text
            ed = sorted(ed, reverse=True)
            if any(lo < hi2 for (lo, _, _), (_, hi2, _) in zip(ed, ed[1:])):
                raise Refuse('%s: two of the edits overlap' % rel)
            for lo, hi, new in ed:
                out = out[:lo] + new + out[hi:]
            files[rel] = out.encode('latin-1')
        _write(tree.root, tree, files)
    print('ANALYSE: %d members of %s: %d private, %d kept (%d used by the dispatcher, %s%d maybe read before a handler '
          'writes them); %s%s' % (len(members), struct, len(private), len(members) - len(private), len(keep),
                                  '%d declared so that they cannot move, ' % len(fixed) if mode == 'refs' else '', carried,
                                  'written: %s' % ', '.join(sorted(edits)) if edits else 'nothing written',
                                  '; %s removed' % struct if empty else ''))
    return 0


def main(argv=None):
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, 'reconfigure'):
            stream.reconfigure(errors='backslashreplace')
    ap = argparse.ArgumentParser(prog='extract.py', description='Moves the branches of a dispatch chain into handler '
                                 'functions and proves the move. The module docstring is the manual.')
    sub = ap.add_subparsers(dest='command', required=True)
    s = sub.add_parser('survey')
    s.add_argument('file')
    s.add_argument('function')
    s.add_argument('key', nargs='?')
    s.set_defaults(fn=cmd_survey)
    s = sub.add_parser('apply')
    s.add_argument('job')
    s.add_argument('root')
    s.add_argument('--dry-run', action='store_true', help='plan and prove, write nothing')
    s.set_defaults(fn=cmd_apply)
    s = sub.add_parser('verify')
    s.add_argument('old')
    s.add_argument('new')
    s.add_argument('job')
    s.set_defaults(fn=cmd_verify)
    s = sub.add_parser('analyse')
    s.add_argument('root')
    s.add_argument('file')
    s.add_argument('function')
    s.add_argument('struct')
    s.add_argument('--write', action='store_true', help='make the private members handler locals')
    s.set_defaults(fn=cmd_analyse)
    try:
        a = ap.parse_args(argv)
    except SystemExit as e:
        if e.code:
            print('EXTRACT: ERROR usage, see the message above')
        return e.code
    try:
        return a.fn(a)
    except Usage as e:
        print('EXTRACT: ERROR %s' % e)
        return 2
    except Exception:
        import traceback
        traceback.print_exc()
        print('EXTRACT: ERROR internal error, see the traceback above')
        return 2


if __name__ == '__main__':
    sys.exit(main())
