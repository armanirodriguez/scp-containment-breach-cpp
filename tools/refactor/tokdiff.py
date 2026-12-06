#!/usr/bin/env python3
r"""tokdiff.py - token-level proof that a C++ commit only reformatted, moved or renamed code.

Python 3.11, standard library only. Command-line tool and module (lex(), code(), chunk()).

    tokdiff.py same OLD NEW [--ignore-comments] [--removed-comments-match REGEX ...]
    tokdiff.py moves OLD NEW [--allow NAME ...] [--ignore-comments] [--removed-comments-match REGEX ...]
    tokdiff.py functions OLD NEW [--expect-changed NAME,NAME...]
    tokdiff.py rename-check MAP OLD NEW [--allow-existing NAME ...] [--ignore-comments]
    tokdiff.py rename MAP PATH... [--allow-existing NAME ...]
    tokdiff.py chunks PATH... [--list]            (what the chunker sees; not a proof)
    every command: [--allow-hazard NAME ...] [--max-diffs N]

Exit code 0 = proven identical, 1 = differences or something the tool cannot judge, 2 = usage or internal
error. The last output line is "TOKDIFF: IDENTICAL ..." or "TOKDIFF: DIFFERENT ..." ("TOKDIFF: ERROR ..." with
exit code 2). OLD and NEW are two files or two directory trees. In a tree the files with a C/C++ extension
(SOURCE_EXT) are lexed and matched by relative path. Every other file of the tree is compared byte for byte
(a file on one side only or with other bytes is a difference: a table.inc that a source file includes is
code too); directories whose name starts with a dot are skipped and named in the output. Two trees without
any C/C++ file are a usage error (a wrong path proves nothing). Every option that takes a NAME can be
repeated and takes comma-separated lists.

COMMANDS

same          Same token stream in every file; a file on one side only is a difference. Comments are tokens
              too, compared with trailing whitespace stripped and line ends normalised. --ignore-comments
              takes them out of the verdict but prints every comment added or removed, per file, as
              multisets. With --removed-comments-match REGEX (re.search on the comment text, "//" included)
              the verdict fails if a removed comment matches no REGEX or if any comment was added.
moves         Same multiset of top-level chunks over the whole tree, whatever file a chunk is in: same tokens
              and same enclosing namespace path. Comments are compared as one multiset over the tree (same
              two comment options as "same"). #include, "#pragma once" and include guards at file level are
              listed per file and need not match (an #include inside a namespace or extern "C" block is an
              ordinary chunk and must match, and so is an #include of a file of the tree without a C/C++
              extension: nobody has read what table.inc holds). A file of the tree that is included inside
              a block (a namespace, extern "C", a function body, a class), or by such a file, or by a file
              without a C/C++ extension, does not hold what its chunks look like (statements, members of the
              namespace): it is taken as a whole and must have the same tokens on both sides (PROBLEM
              include). An #include without a header name (#include MACRO) is CANNOT JUDGE as soon as one
              file differs. PROBLEMS make the verdict DIFFERENT unless
              --allow names them; --allow NAME accepts every problem with that name (NAME as printed in the
              square brackets), --allow RULE:NAME only those of one rule (--allow init-order:std::string).
              All rules work per translation unit (see "moves, translation units" below).
                internal/macro  a static / anonymous-namespace / const declaration or a macro: every chunk
                                that mentions the name must keep its place relative to the definition
                                (before it, after it, not in the same translation unit). So a user that
                                leaves the file, a foreign user that joins it and a swap of definition and
                                user are reported. Where such a definition has state and is in several
                                translation units (a static variable in a header; a static function with
                                a static local, or one that uses such a variable), each unit has its own
                                copy: a user that goes to another unit is reported even though it still
                                stands behind "the" definition.
                units           an internal-linkage variable that is not a constant and is now in more or
                                fewer translation units (static int n; moved into a header: one copy per
                                unit); chunks that were compiled and now are in no translation unit (a
                                header nobody includes any more), or the reverse (NAME is the file); a
                                function or variable that has two definitions with external linkage and
                                other tokens (they cannot be linked into one program: the tree holds
                                several programs or variants, win_main.cpp and posix_main.cpp each with
                                a run(), and the tool does not know which file belongs to which) and
                                that is now compiled in other translation units.
                repeat          a translation unit that includes a file without include guard more than
                                once (on one side at least). The chunks of such a file stand at several
                                places, and the other rules know one place per chunk. So the unit must
                                expand to the same chunks in the same order on both sides. NAME is the
                                file.
                init-order      a namespace-scope variable with a non-literal initialiser (also one in
                                parentheses or inside a conditional block; a user-defined literal is a
                                call) that is now compiled in other translation units (it moved to
                                another .cpp file, its header gained or lost an includer), or that is now
                                initialised before a start-up variable it followed in its translation
                                unit, through #includes too. Variables of class type without such an
                                initialiser (std::string s;) run a constructor at start-up too: they are
                                reported when they change their translation unit or swap places, and
                                --allow takes their type name (--allow init-order:std::string) once
                                somebody has checked that its constructor does not use other globals.
                scope           the same tokens inside a namespace / extern "C" block on one side only
                                (--allow accepts it), or inside a conditional block on one side only (never
                                accepted: the #if lines themselves are unmatched).
                context         a chunk that changes what follows without being named: a #pragma or other
                                directive, a conditional block, a using-directive, an #include inside a
                                block. The chunks that follow it must stay the same. A #define or #undef is
                                one for the headers outside the tree: the #includes of such headers that
                                follow it, and the chunks behind them, must stay the same (NOMINMAX before
                                windows.h). NAME is what the report prints: --allow "#ifdef _MSC_VER".
                ambiguous       a name whose meaning depends on which declarations stand before the
                                user: overloads (prototypes and definitions, also in different namespaces,
                                also "int area(Shape *s);", which the chunker cannot tell from a
                                variable), prototypes with different default arguments, a type or an
                                alias defined twice with different tokens, enumerators, every operator
                                function, and every type: with only its forward declaration (or none) in
                                front, "delete p" and a cast compile and do something else. The
                                declarations visible before each user must stay the same. A prototype or
                                an extern declaration without "=" may change sides of a type definition:
                                it means the same with a complete and an incomplete type.
                guard           an include guard that can be more than a guard: its macro is the guard of
                                two files, or other code mentions it; a file whose guard macro appeared,
                                went or changed (if the compiler options or a header outside the tree
                                define that macro, the compiler skips the file; "#pragma once" has no
                                macro and is free); a file that gained or lost its guard / "#pragma once"
                                while a translation unit includes it more than once.
                include         the tool does not read headers outside the tree, so it cannot see what a
                                chunk loses or gains with them. Reported: a chunk that no longer has such
                                an #include in front of it (in its translation unit, through the headers
                                of the tree too); a chunk that came to another file or translation unit
                                and has one in front of it that it had not (a new #include line in a file
                                is free for the chunks that stay in that file); an #include line that is
                                there on both sides (same file, same text) and that stood behind a chunk
                                and now stands in front of it (windows.h in front of a call of min()),
                                unless another #include of that header was in front already (that is
                                rule reinclude). An #include of such a header
                                that exists on one side only and stands after another chunk of its file
                                is reported too (its place can matter, and nothing on the other side
                                says where it was). NAME is the header as written: --allow "<format>".
                                The same rule reports a file of the tree that is included inside a
                                block and differs, and an #include inside a chunk that names another
                                file of the tree after the chunk moved (NAME is the file).
                reinclude       a file that is not read is included in front of a chunk on both sides,
                                but not equally often (two headers that both include "engine.h" and
                                whose order changed; a struct that leaves the lines between a second
                                pshpack1.h and poppack.h; a chunk that comes to a file which includes
                                "engine.h" once more). That changes nothing if the file has an include
                                guard, and the tool cannot see whether it has one. Free for the headers
                                of the standard library (<vector>; not <cassert>); for another header
                                --allow reinclude:NAME says "it has a guard" without accepting anything
                                else about it.
              It ends with a summary: chunks per kind and how many moved from which file to which.
functions     Matches function definitions (also inside conditional blocks) by namespace path, qualified
              name and parameter-list tokens, and lists which are token-identical, which changed (in the
              head, the body or both) and which are on one side only. Comments do not count. Without the
              option the verdict is IDENTICAL if no function changed, was added or was removed; with
              --expect-changed only if exactly the named functions changed and none was added or removed.
              An entry of --expect-changed is [FILE:]NAME[(PARAMETERS)], NAME with or without its
              namespaces and class, and must name exactly one function of OLD: "Over" is refused when there
              are two overloads or two file-local functions Over, "a.cpp:Over" or "Over(float a)" says which
              (a comma inside the parentheses does not end the entry; parentheses that do not match are a
              usage error). A function is matched with the one of the same name and parameters in the same
              file first (token-identical or changed), then with one in another file (it moved). So two
              programs in one tree that each have a "run" are not mixed up. Functions with the same name
              and parameters in several files are matched in their own file only as soon as one of them
              has internal linkage (file-local helpers): static, an anonymous namespace, an earlier static
              prototype in its translation unit, or a macro of the tree in its head, which may hide
              "static".
              CANNOT JUDGE: a file of the tree that is included inside a block (a function body: its
              statements are part of that function) or by such a file and that differs; an #include
              without a header name inside a block; a file without a C/C++ extension that an #include
              names and that differs (the tool does not read it, it can hold the code of a function).
              --allow-hazard FILE accepts the first and the last.
              Everything that is not a function definition is counted and listed but is not part of the
              verdict (that is how "only declarations changed" is proven). A member function defined inside
              its class belongs to the class chunk, a lambda to its variable and a macro body to its
              #define, so they are in that list and not in the verdict.
rename-check  NEW equals OLD after the renames of MAP, file by file, comments included.
rename        Applies MAP in place. Only the bytes of the renamed identifier tokens change. The result is
              built in memory and checked exactly as rename-check checks it (hazards included) before
              anything is written; then every file is written to a temporary file next to it and moved
              into place. If a file cannot be written the others are put back and the command ends with a
              plain error (exit 2). A file that is named twice (also as a.cpp and A.CPP on a file system
              without case, or through a link) is renamed once and keeps the name it has on the disk.
              Prints the replacements per rule.
              MAP: one rule per line, "#" starts a comment.
                Old New             every identifier token Old
                field Old New       the field Old: after "." or "->", and where a data member is declared
                                    (a declarator directly in the body of a struct, class or union)
                nonfield Old New    every other Old (globals, locals, parameters, functions, types)
                member Old New      only where the previous token is "." or "->"
                nonmember Old New   only elsewhere (this includes the declaration of a field)
              Identifiers in strings, character literals, comments and #include header names are never
              renamed. In directives they are renamed in #define, #undef, #if/#ifdef/#ifndef/#elif, #error,
              #warning and a computed #include; never in a #pragma, #line or unknown directive and never
              inside __pragma( ) or _Pragma( ), where a word can be a keyword of the pragma (pack(push)):
              a renamed name that occurs there, also inside a string of a pragma (push_macro("NAME")), is
              reported as CANNOT JUDGE.
              The map is refused when it could merge or split names: two rules for one source in one
              context; two sources with one target, in whatever contexts (a field is declared in one context
              and used in another); a field whose declaration and whose uses after "." / "->" would get
              different names (use "field" and "nonfield"); a target that already occurs in the files as an
              identifier that the map does not rename away (in any context). The report says where;
              --allow-existing NAME accepts a target a human has checked. A keyword is never a source or a
              target.

DESIGN DECISIONS

Bytes. Files are read as bytes and decoded as Latin-1, so one character is one byte: nothing can fail to
decode and every offset is a byte offset. Bytes >= 0x80 and "$" are identifier characters (/utf-8 sources),
also inside a pp-number and as the suffix of a literal: 1$ and "a"$x are one token each, as for MSVC.
White space is ASCII white space only, in the sources and in the map: 0x85 and 0xA0 are bytes of UTF-8
letters (Python's str.split() and str.strip() would take them for blanks).
A UTF-8 byte order mark is skipped and kept by rename.

Tokens. Identifiers; pp-numbers (digit separators, hex, exponents, suffixes); string and character literals
with u8/u/U/L prefixes and user-defined suffixes; raw strings; punctuators by maximal munch, with the "<::"
exception; comments; directives. Token.text is the spelling after line splicing. Comment text has trailing
whitespace stripped on every line and LF line ends; raw string text has LF line ends and keeps a
backslash-newline, as the compiler does. Two tokens are equal when kind and text are equal, two directives
when also the spellings of their sub-tokens are (key()): the text alone cannot tell PFX"abc" from L"abc".

">>" against "> >". ">>" is one token and never equal to "> >". Joining "> >" is harmless only where both
close template argument lists; "a >> b" against "a > > b" and "operator> >" against "operator>>" are read
differently, and telling the cases apart needs a parser. src/game has no "> >", so clang-format has nothing
to join and the strict rule costs nothing. A difference that is only a change of token boundaries is
reported as such.

Line splices. Backslash-newline is removed everywhere except inside raw strings, so a "//" comment that
ends in a backslash swallows the next line here as it does in the compiler: if a formatter strips the
blanks after such a backslash, the swallowed code shows up as missing tokens. Backslash, blanks, newline is
a splice for some compilers and not for others; at the end of a "//" comment or in a directive it is
reported as CANNOT JUDGE. So is a splice inside a number: MSVC ends the number there ("1e\<newline>+1" is
"1e" "+1"), the standard does not.

Directives. A directive is one token that ends at its unspliced newline (a block comment or a raw string
inside it may span lines). Its text is rebuilt from its sub-tokens (Token.sub), which keep their positions
for rename. In #if/#ifdef/#ifndef/#elif/#else/#endif/#undef and #pragma whitespace carries no meaning and the
text is the sub-tokens joined by one blank (the compiler reads a pragma as tokens; clang-format respaces
them: it turns "disable: 4100" into "disable : 4100"). The exception is a #pragma with a "<" in it
(include_alias(<a.h>, <b.h>) holds header names): it keeps its blanks like the directives below. In every
other directive the text keeps where whitespace stood and where it did not, each run as one blank:
"#define F(x)" and "#define F (x)" differ, and so do "#define A x+y" and "#define A x + y", because the #
operator can see the difference. Only the parameter list of a function-like macro is free of that: "(a,b)"
and "(a, b)" are equal, no operator can see its blanks. (So clang-format of a macro body with operators is
still a difference: decided for soundness.) Comments inside a directive count as whitespace there and
follow the directive as ordinary comment tokens. The <...> or "..." of #include and __has_include is one
header-name sub-token.

CANNOT JUDGE. Reported loudly and never IDENTICAL:
  - lexer trouble: a stray character, an unterminated comment or raw string, a lone CR, a UTF-16 file, the
    control character 0x1A (Ctrl-Z ends the file for some compilers), a
    digraph (<% %> <: :> %: %:%:; they are lexed, but not equated with { } [ ] #); a quote without partner
    (also in a directive, "#error don't": compilers disagree about what follows it, so the rest of the line
    is one token and nothing in it starts a comment); a raw string with a line that starts with "#" (in a
    block that the preprocessor skips, MSVC does not know raw strings and takes such a line for a directive);
  - in a file that differs from its counterpart: __LINE__, __FILE__, __COUNTER__, source_location and the
    __builtin_ forms (their value follows the position); a use of a macro of the compared files that
    reaches one of them through its body, wherever that macro is defined; a use of assert or of a macro of
    the compared files that uses the # operator, directly or through another such macro (the string it
    makes shows the blanks and the names in its arguments; the tool reports the use, it does not analyse
    it). The macros of a file of the tree without a C/C++ extension count as well if an #include names
    that file (m.inc with "#define STR(x) #x": such a file is lexed for its directives);
  - for the rename commands also, in a file that the rename changes: "##" in a #define, a use of a macro
    that pastes (wherever it is defined) and a stringizing macro used in a directive; and in every file as
    soon as one token is renamed: a #define whose body holds a renamed name while the files have
    stringizing or pasting macros; __FUNCTION__, __func__, __FUNCSIG__, __FUNCDNAME__, __PRETTY_FUNCTION__
    and typeid (their value holds a name); a renamed name in a #pragma, #line or unknown directive, inside
    __pragma( ) or _Pragma( ), in a string of a pragma, or in the arguments of a macro of the tree that hands
    them to __pragma( ) (the only one of these places where it is renamed); a renamed name in an #if,
    #ifdef, #undef or computed #include that no compared file defines (a macro from the compiler options
    keeps its name); an
    included file without a C/C++ extension; and, when the map renames a field and another use of the name
    differently, a plain mention where it may be the field: inside a class, in the definition of a member
    function or of a static data member (int P::total = base;), after "::", in code with unmatched braces,
    and in a directive (a macro body is read where the macro is used; there a macro parameter after "." or
    "->" is reported too, it is no field).
    A hazard found under its new name in NEW counts as the old name, so one --allow-hazard is enough.
  - for "moves" also, as soon as one file differs: a use of a macro that pastes (##), in any file. The name
    it builds is not a token, so the tool cannot check that its user and its declaration stay together.
  --allow-hazard NAME accepts one of them.
  Not seen at all: macros defined outside the compared files, and names declared outside them (an engine
  function with the name of a game function). Trigraphs are not translated (MSVC does not either).

Chunks. chunk() splits a file's tokens (comments left out) into top-level chunks in file order:
  include, pragma_once, define, undef, directive (any other directive), conditional (#if ... #endif, atomic;
  its branches are chunked again into Chunk.inner for "functions" and for the scope report), guard, function,
  prototype, variable, extern_decl, type (struct/class/union/enum definition), type_decl (forward
  declaration), typedef, using, using_directive, namespace_alias, static_assert, empty (";"), declaration,
  unclassified.
  Namespace and extern "C" blocks are entered; their chunks carry the enclosing path ("<anon>" for an
  anonymous namespace, "inline X", 'extern "C"').
  An include guard (#ifndef X / #define X as the first two tokens, "#pragma once" lines before them allowed,
  the matching #endif as the last token, no #else) is not a conditional block: its three lines are "guard"
  chunks, treated like "#pragma once", and the header's contents are chunked normally. Without this a
  guarded header would be one chunk.
  "T name(args);" is a prototype when the list is empty, when the return type is void, or when one
  argument is something that no expression can be (_params() has the list: "const ...", "int a", "int *",
  two names in a row, "vector<int> v", "...", "int (*cb)(int)"), and nothing in the list is something that
  only an expression has. "int(a)", "int{g()}", "float(a) * float(b)", "not a", "a < b > c" and "Foo(x)" prove
  nothing: they are, or can be, expressions. It is a variable when every argument is a literal; else it is
  a "declaration": a prototype or a variable with a dynamic initialiser, which needs type information. A
  declaration, like "NAME(args);" (a macro call), is treated as a variable with a non-literal initialiser
  and, for the ambiguous rule, as the prototype it may be. "moves" and "functions" know more than one file
  shows: a name that the tree declares as a type and as nothing else counts like a built-in type word
  ("int area(Shape *s);" and "int f(bbRef<Rooms> r);" are prototypes then), and a prototype with a macro of
  the tree among its arguments is a declaration (the macro can be an operator).
  A literal with a user-defined suffix (0_slot, "x"_hash, "x"s) is a call, not a literal: its variable has a
  non-literal initialiser.
  Chunk.names has every name a chunk declares: all declarators ("static V x(1), y(2);", "int f(), g();"),
  the names of a structured binding, the members of an anonymous union, the enumerators of an enum, the
  name inside a parenthesised declarator ("int (*cb)(int)", "int (*pick())(int) { }"). A free operator
  function is named "operator<".
  "unclassified" is a real failure: unbalanced brackets, an #if without #endif, a conditional directive that
  splits a bracket pair, a directive in the middle of a declaration head, a namespace header with something
  unexpected in it, a declaration that never ends, blocks nested deeper than the chunker can follow. The
  chunk then runs to the end of the enclosing block; "moves" and "functions" refuse to judge it.
  Chunk.internal: static, anonymous namespace, or a const/constexpr variable that is neither extern nor
  inline, however it is initialised (const applies to the object: "const char *p" is not internal, "const
  char *const p" is). "moves" and "functions" add what one file cannot show: a declaration whose head holds a
  macro of the tree (it may hide "static"; its arguments, and its body where the macro is the whole
  declarator, count as names the chunk declares: "COUNTER(hits);"), and a name that an earlier declaration
  in the same translation unit made static ("static int f();" in a header, "int f() { }" in the file).
  A function chunk ends at its closing brace (after the handlers of a function-try-block); Chunk.params and
  Chunk.body are index ranges into Chunk.tokens. "<" in a declaration head counts as a template bracket.

moves, translation units. "Before", "after" and "visible" are judged per translation unit, not per file. An
#include that names a file of the tree (relative to the including file, to the root, or by a unique path
suffix) is expanded where it stands, at file level or inside a block; a file with a guard or "#pragma once"
only the first time (one without, expanded twice by a unit: rule "repeat"; one included inside a block:
it must stay the same, see "moves" above). A translation unit starts at every .c/.cc/.cpp/.cxx file and at every file that nobody
includes (such a header is compiled by nobody: it counts as a unit only in a tree without any .cpp file).
So a chunk of a header stands before the chunks of every file that includes it above them, a split of a
header into two that the old one includes changes nothing, and a macro that moves into a header which
another file includes is reported there. Headers outside the tree are not read; neither are the files of
the tree without a C/C++ extension (one that an #include names is lexed for its #defines and #includes).
A chunk is compared with its partner unit by unit, never over all units at once (a #define that goes from
a.cpp to b.cpp, above the #include of the same header, changes that header in both). Which OLD unit
belongs to which NEW one: the units with the same root file; and the units between which a chunk moved
that is in one unit on both sides (code went from Main.cpp to a new Main_b.cpp: what Main_b.cpp sees of
game.h is compared with what Main.cpp saw). A chunk without any such pair is compared in every combination
of its units. A header's chunk (in several units on both sides) cannot leave a unit, so for it only what
stands before it counts, and definitions with the same tokens count alike (the same "#define NOMINMAX" at
the top of a.cpp and of b.cpp is one thing for the header below it; their state is the units rule's job).

moves, pairing. A chunk's identity is its namespace path plus its tokens. Equal chunks are paired. Where the
same chunk exists several times (two files with "static int n;") a copy is paired with the one in its own
file, else with the one in the file most of its neighbours went to. That is one pairing of several; another
choice could add a PROBLEM but not hide one, because equal definitions are interchangeable. #includes of
headers outside the tree are paired per file by their text.

moves, mentions. In the internal/macro rule a mention after "." or "->" is not a mention of a namespace-scope
name, and neither is one in the scope of a parameter or block-scope variable of that name (free_mention():
"int n = 0;" in a function body hides a file-static n from there to the end of the block). Only plain
declarations are recognised; anything else (pointers, references, declarations in for/if heads, "::n", a
directive in the chunk) stays a mention. For a macro every spelling of the name is a mention. A chunk that
uses a macro also mentions every identifier of the macro's bodies, and of the macros in them. A use of an
operator token is a mention of the operator function of that spelling ("!=" also of operator==, the
relational operators also of operator<=>).

Known limits, by decision: the order of the #includes of headers outside the tree among themselves is not
compared, and neither is what such a header holds (an #include of one that is dropped behind the last chunk
of its file goes unnoticed); the tree is taken to be one
program (two external definitions of one name are the only sign of several that the tool looks for); the
init-order rule does not know which constructors are harmless (hence
--allow init-order:TYPE); definitions inside a conditional block are not named (the block is one chunk
whose surroundings must stay); state is found by name (a static variable, a static local, and the
internal-linkage or header chunks that mention them), not through pointers handed around.
"""
import argparse
import bisect
import difflib
import os
import posixpath
import re
import shutil
import sys
from collections import Counter, defaultdict

IDENT, NUMBER, STRING, CHAR, PUNCT, COMMENT, DIRECTIVE, HEADER, OTHER = (
    'identifier', 'number', 'string', 'char', 'punct', 'comment', 'directive', 'header', 'other')
SOURCE_EXT = {'.c', '.cc', '.cpp', '.cxx', '.h', '.hh', '.hpp', '.hxx', '.inl', '.ipp'}

KEYWORDS = set('''alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t
char32_t class compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield
decltype default delete do double dynamic_cast else enum explicit export extern false float for friend goto if
inline int long mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public
register reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch
template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile
wchar_t while xor xor_eq'''.split())

# ---------------------------------------------------------------------------------------------- tokenizer

_PUNCT = ['%:%:', '<<=', '>>=', '<=>', '->*', '...', '##', '<:', ':>', '<%', '%>', '%:', '::', '.*', '->',
          '+=', '-=', '*=', '/=', '%=', '^=', '&=', '|=', '==', '!=', '<=', '>=', '&&', '||', '<<', '>>',
          '++', '--'] + list('{}[]#();:?.~!+-*/%^&|=<>,')
_DIGRAPHS = {'%:%:', '<:', ':>', '<%', '%>', '%:'}
_I0 = r'A-Za-z_$\x80-\xff'      # identifier characters; a literal suffix and a pp-number take the same ones
_ID = '[%s][%s0-9]*' % (_I0, _I0)
_MASTER = re.compile(
    r'(?P<ws>[ \t\r\f\v]+)'
    r'|(?P<nl>\n)'
    r'|(?P<lc>//[^\n]*)'
    r'|(?P<bc>/\*[\s\S]*?\*/)'
    r'|(?P<ubc>/\*)'
    r'|(?P<raw>(?:u8|[uUL])?R")'
    r'|(?P<str>(?:u8|[uUL])?"(?:[^"\\\n]|\\[^\n])*"(?:' + _ID + r')?)'
    r"|(?P<chr>(?:u8|[uUL])?'(?:[^'\\\n]|\\[^\n])*'(?:" + _ID + r")?)"
    r"|(?P<num>\.?[0-9](?:[eEpP][+-]|'[0-9" + _I0 + r"]|[0-9." + _I0 + r"])*)"
    r'|(?P<id>' + _ID + ')'
    r'|(?P<punct><(?=::(?![:>]))|' + '|'.join(map(re.escape, _PUNCT)) + ')'
    r'|(?P<other>[\s\S])')
_KIND = {'str': STRING, 'chr': CHAR, 'num': NUMBER, 'id': IDENT, 'punct': PUNCT, 'other': OTHER}
_SPLICE = re.compile(r'\\\r?\n')
_LONE_CR = re.compile(r'\r(?!\n)')
_RAWOPEN = re.compile(r'"([^ ()\\\t\v\f\n]{0,16})\(')
_HEADER = re.compile(r'<[^>\n]*>|"[^"\n]*"')
_IDENT = re.compile(_ID)
_BS_END = re.compile(r'\\[ \t\r\f\v]*$')
_HASH_LINE = re.compile(r'\n[ \t\f\v]*(?:#|%:)')
_BLANKS = ' \t\r\f\v'       # str.strip() without argument would also take 0x85, 0xA0 and 0x1C-0x1F: bytes of UTF-8 characters
_WS_FREE = {'if', 'ifdef', 'ifndef', 'elif', 'elifdef', 'elifndef', 'else', 'endif', 'undef', 'pragma'}
_INCLUDES = {'include', 'import', 'include_next'}


class Token:
    """kind, text (see the module docstring), file, line and col (1-based, col in bytes), start and end (byte
    offsets in the file), ws (whitespace, a comment or a line start stands before it), sub (the sub-tokens
    of a directive, "#" first)."""
    __slots__ = ('kind', 'text', 'file', 'line', 'col', 'start', 'end', 'ws', 'sub')

    def __init__(self, kind, text, file, line, col, start, end, ws, sub=None):
        self.kind, self.text, self.file, self.line, self.col = kind, text, file, line, col
        self.start, self.end, self.ws, self.sub = start, end, ws, sub

    def __repr__(self):
        return 'Token(%s %r %s:%d:%d)' % (self.kind, self.text, self.file, self.line, self.col)


def directive_name(t):
    """'define' for a "#define" directive token, '' for "#" alone or "# 12"."""
    return t.sub[1].text if len(t.sub) > 1 and t.sub[1].kind == IDENT else ''


def key(t):
    """What two tokens are compared by: kind and text, for a directive also the spellings of its sub-tokens
    (the text alone cannot tell PFX"abc" from L"abc" in a #define)."""
    return (t.kind, t.text) if t.sub is None else (t.kind, t.text, tuple(s.text for s in t.sub))


def directive_text(sub, texts=None):
    """The comparison text of a directive from its sub-tokens (texts: their spellings, if renamed)."""
    tx = texts or [t.text for t in sub]
    if len(sub) < 2:
        return tx[0]
    if sub[1].kind != IDENT:
        return tx[0] + ''.join((' ' if t.ws else '') + x for t, x in zip(sub[1:], tx[1:]))
    if tx[1] in _WS_FREE and not (tx[1] == 'pragma' and '<' in tx):     # include_alias(<a.h>, ...): a header name
        return tx[0] + ' '.join(tx[1:])
    out, k = tx[0] + tx[1], 2
    if tx[1] == 'define' and len(sub) > 3 and tx[3] == '(' and not sub[3].ws and ')' in tx[4:]:
        k = tx.index(')', 4) + 1                # a function-like macro: blanks in its parameter list mean nothing
        out += ' ' + tx[2] + '(' + ''.join(x + ' ' * (x == ',') for x in tx[4:k - 1]) + ')'
        if k == len(sub):
            return out
        out += ' ' + tx[k]
        k += 1
    return out + ''.join((' ' if i == 0 and k == 2 or t.ws else '') + x
                         for i, (t, x) in enumerate(zip(sub[k:], tx[k:])))


def lex(data, file=''):
    """Tokens of a source file given as bytes -> (tokens, issues). An issue is (file, line, message):
    something that cannot be judged. Never raises on odd bytes."""
    raw = data.decode('latin-1')
    issues = []
    pos = 0
    if raw.startswith('\xef\xbb\xbf'):
        pos = 3
    elif raw[:2] in ('\xff\xfe', '\xfe\xff'):
        issues.append((file, 1, 'UTF-16 byte order mark: not an ASCII or UTF-8 source file'))
    m = _LONE_CR.search(raw)
    if m:
        issues.append((file, raw.count('\n', 0, m.start()) + 1, 'carriage return without line feed'))
    if '\x1a' in raw:
        issues.append((file, raw.count('\n', 0, raw.index('\x1a')) + 1, 'control character 0x1A (Ctrl-Z): '
                       'a compiler may take it for the end of the file'))
    # Line splices: s is the text without them; cut_l / cut_r are where each one stood in s / in raw and
    # cum[k] is the length of the first k of them.
    cut_l, cut_r, cum = [], [], [0]
    if '\\\n' in raw or '\\\r\n' in raw:
        parts, last = [], 0
        for m in _SPLICE.finditer(raw):
            parts.append(raw[last:m.start()])
            cut_r.append(m.start())
            cut_l.append(m.start() - cum[-1])
            cum.append(cum[-1] + m.end() - m.start())
            last = m.end()
        parts.append(raw[last:])
        s = ''.join(parts)
    else:
        s = raw
    lines = [0] + [m.end() for m in re.finditer('\n', raw)]
    right, left = bisect.bisect_right, bisect.bisect_left

    def tok(kind, text, a, e, ws):
        if cut_l:
            a, e = a + cum[right(cut_l, a)], e + cum[left(cut_l, e)]
        ln = right(lines, a)
        return Token(kind, text, file, ln, a - lines[ln - 1] + 1, a, e, ws)

    out, sub, pending = [], None, []        # sub: the directive being read; pending: comments inside it
    bol, last_end, hdr = True, -1, 0        # hdr 1: a header name comes next; 2: after __has_include
    n, match, no_close = len(s), _MASTER.match, set()
    while pos < n:
        m = match(s, pos)
        g, e = m.lastgroup, m.end()
        if g == 'ws':
            pos = e
            continue
        if g == 'nl':
            if sub is not None:
                out.append(Token(DIRECTIVE, directive_text(sub), file, sub[0].line, sub[0].col,
                                 sub[0].start, sub[-1].end, True, sub))
                out.extend(pending)
                sub = None
            bol, hdr, pos = True, 0, e
            continue
        if g in ('lc', 'bc', 'ubc'):
            if g == 'ubc':
                e = n
            text = s[pos:e]
            if g == 'lc':                               # ends before the blanks and the CR of the line end
                t = tok(COMMENT, text.rstrip(_BLANKS), pos, pos + len(text.rstrip(_BLANKS)), True)
            else:
                t = tok(COMMENT, '\n'.join(x.rstrip(_BLANKS) for x in text.replace('\r\n', '\n').split('\n')), pos, e, True)
            if g == 'ubc':
                issues.append((file, t.line, 'comment without end'))
            elif g == 'lc' and _BS_END.search(text):
                issues.append((file, t.line, 'backslash, then blanks or the end of the file, at the end of '
                               'a // comment: compilers disagree whether the next line belongs to it'))
            (out if sub is None else pending).append(t)
            pos = e
            continue
        ws = pos != last_end
        if hdr == 1:
            hdr = 0
            hm = _HEADER.match(s, pos)
            if hm:
                sub.append(tok(HEADER, hm.group(), pos, hm.end(), ws))
                pos = last_end = hm.end()
                continue
        if g == 'raw':
            q = e - 1                                           # the opening quote, in s and in raw
            rq = q + cum[right(cut_l, q)] if cut_l else q
            rm = _RAWOPEN.match(raw, rq)
            close = -1
            if rm and rm.group(1) not in no_close:              # (a search that failed once fails again)
                close = raw.find(')' + rm.group(1) + '"', rm.end())
                if close < 0:
                    no_close.add(rm.group(1))
            if close >= 0:
                rend = close + len(rm.group(1)) + 2
                e = rend - cum[left(cut_r, rend)] if cut_r else rend
                text = s[pos:q] + raw[rq:rend].replace('\r\n', '\n')
                sm = _IDENT.match(s, e)                         # user-defined suffix
                if sm:
                    text, e = text + sm.group(), sm.end()
                t = tok(STRING, text, pos, e, ws)
                if _HASH_LINE.search(text):
                    issues.append((file, t.line, 'raw string with a line that starts with "#": inside a skipped '
                                   '#if block the compiler does not know raw strings and reads that line as a directive'))
                (out if sub is None else sub).append(t)
                bol, hdr, pos, last_end = False, 0, e, e
                continue
            issues.append((file, tok(OTHER, '', pos, e, ws).line, 'raw string without a valid start or end'))
            g, e = 'id', _IDENT.match(s, pos).end()             # go on with the prefix as an identifier
        kind, text = _KIND[g], s[pos:e]
        if g == 'other' and text in '\'"':                      # the compiler reads a literal to the end of the line
            e = s.find('\n', pos)
            text = s[pos:n if e < 0 else e].rstrip(_BLANKS)
            e = pos + len(text)
        t = tok(kind, text, pos, e, ws)
        if g == 'other' and text[0] in '\'"':
            issues.append((file, t.line, 'quote without partner%s: a literal without end, the rest of the line '
                           'is not lexed' % (' in a directive' if sub is not None else '')))
        elif g == 'other' and (sub is None or text == '\\'):
            issues.append((file, t.line, 'stray character %r (or a literal without end)' % text))
        elif g == 'punct' and text in _DIGRAPHS:
            issues.append((file, t.line, 'digraph %s' % text))
        elif g == 'num' and cut_l and right(cut_l, pos) < left(cut_l, e):
            issues.append((file, t.line, 'line splice inside the number %s: MSVC ends the number there, '
                           'the standard does not' % text))
        if sub is not None:
            sub.append(t)
            if kind == IDENT:
                if len(sub) == 2 and text in _INCLUDES:
                    hdr = 1
                elif text in ('__has_include', '__has_include_next'):
                    hdr = 2
            elif hdr == 2:
                hdr = 1 if text == '(' else 0
        elif bol and g == 'punct' and text in ('#', '%:'):
            sub, pending = [t], []
        else:
            out.append(t)
        bol, pos, last_end = False, e, e
    if sub is not None:
        out.append(Token(DIRECTIVE, directive_text(sub), file, sub[0].line, sub[0].col,
                         sub[0].start, sub[-1].end, True, sub))
        out.extend(pending)
    return out, issues


def code(tokens):
    """The tokens without the comments."""
    return [t for t in tokens if t.kind != COMMENT]


# ------------------------------------------------------------------------------------------------ chunker

_OPEN = {'(': ')', '[': ']', '{': '}'}
_CLOSERS = set(_OPEN.values())
_IFS = {'if', 'ifdef', 'ifndef'}
_ELSES = {'else', 'elif', 'elifdef', 'elifndef'}
_CLASS_KEYS = {'struct', 'class', 'union', 'enum'}
_BUILTIN = set('void bool char char8_t char16_t char32_t wchar_t short int long float double signed unsigned '
               '__int8 __int16 __int32 __int64'.split())
_SPEC = set('static extern inline const volatile constexpr constinit consteval thread_local mutable register '
            'typename virtual explicit friend typedef struct class union enum final alignas __declspec '
            '__inline __forceinline __cdecl __stdcall __fastcall __vectorcall'.split())
_NONPARAM = set('decltype noexcept alignas alignof sizeof typeof __typeof__ __declspec __attribute__ explicit '
                'requires throw _Pragma __pragma'.split())
_TYPEWORDS = _BUILTIN | set('const volatile struct class enum union typename auto decltype register'.split())
_LITERAL_IDS = _BUILTIN | {'true', 'false', 'nullptr', 'sizeof'}
EXEMPT = ('include', 'pragma_once', 'guard')        # kinds that "moves" lists but does not match


class ChunkError(Exception):
    pass


class Chunk:
    """kind; name (qualified for a function, '' if none); names (every name the chunk declares, unqualified);
    path (enclosing namespaces); file; tokens; index (place in the file's chunk list); line; internal;
    params and body (index ranges into tokens, functions only); inner (chunks of a conditional block's
    branches); order (variables: 0 no start-up code, 1 non-literal initialiser, 2 class type with a literal
    or no initialiser); type_name (variables); const (variables: the object itself is const or constexpr);
    scoped (variables: the declared name is qualified, "int S::count"); note (why it is unclassified); head
    (the identifiers of a declaration's head). Set by "moves": mate (its partner on the other side), where
    ({translation unit: [first, last place in it]}; the chunks inside a conditional block share the one of
    their block), target (the file of the tree that an include chunk names), links (the pairs of an OLD and
    a NEW translation unit in which the chunk is compared with its partner), embeds (the files that the
    #includes inside the chunk name, as resolved in the tree; not for an #include chunk at file scope)."""
    __slots__ = ('kind', 'name', 'names', 'path', 'file', 'tokens', 'index', 'internal', 'params', 'body',
                 'inner', 'order', 'type_name', 'note', 'mate', 'head', 'where', 'target', '_ident', '_ids',
                 'const', 'scoped', 'links', 'embeds')

    def __init__(self, kind, tokens, path, file, name='', names=None, note=''):
        self.kind, self.tokens, self.path, self.file, self.name, self.note = kind, tokens, path, file, name, note
        self.names = names if names is not None else ([name] if name else [])
        self.index, self.internal, self.params, self.body, self.inner = 0, False, None, None, []
        self.order, self.type_name, self.mate, self._ident, self._ids = 0, '', None, None, None
        self.head, self.where, self.target = (), {}, None
        self.const, self.scoped, self.links, self.embeds = False, False, None, ()

    line = property(lambda self: self.tokens[0].line)

    @property
    def ident(self):
        """What "moves" matches: (namespace path, token keys)."""
        if self._ident is None:
            self._ident = (self.path, tuple(key(t) for t in self.tokens))
        return self._ident

    @property
    def macros(self):
        """Names of the macros a chunk defines or undefines (its own directive or directives inside it)."""
        return {t.sub[2].text for t in self.tokens
                if t.kind == DIRECTIVE and directive_name(t) in ('define', 'undef') and len(t.sub) > 2}

    @property
    def context(self):
        """True if the chunk can change the meaning of what follows without being mentioned by name."""
        if self.kind in ('directive', 'conditional', 'using_directive', 'unclassified'):
            return True
        return self.kind not in ('define', 'undef', 'include', 'pragma_once', 'guard') and any(
            t.kind == DIRECTIVE and directive_name(t) not in _IFS | _ELSES | {'endif', 'define', 'undef'}
            for t in self.tokens)

    def ids(self):
        """(every identifier the chunk mentions, those not written after "." or "->")."""
        if self._ids is None:
            every, free, prev = set(), set(), ''
            for t in self.tokens:
                if t.kind == IDENT:
                    every.add(t.text)
                    if prev != '.' and prev != '->':
                        free.add(t.text)
                elif t.kind == DIRECTIVE:
                    names = {s.text for s in t.sub[1:] if s.kind == IDENT}
                    every |= names
                    free |= names
                prev = t.text
            self._ids = (every, free)
        return self._ids

    def __repr__(self):
        return 'Chunk(%s %s %s:%d)' % (self.kind, self.name, self.file, self.line)


def _t(toks, j, hi):
    return toks[j].text if j < hi else ''


def _where(t):
    return '%s:%d' % (t.file, t.line)


def _close(toks, j, hi):
    """Index of the bracket that closes the one at j. Conditional directives inside must not split a pair."""
    if j >= hi or toks[j].text not in _OPEN:
        raise ChunkError('a bracket is missing after ' + _where(toks[min(j, len(toks)) - 1]))
    stack, cond = [], []
    for k in range(j, hi):
        t = toks[k]
        if t.kind == PUNCT:
            x = t.text
            if x in _OPEN:
                stack.append(_OPEN[x])
            elif x in _CLOSERS:
                if not stack or stack.pop() != x:
                    raise ChunkError('bracket %s at %s closes nothing' % (x, _where(t)))
                if not stack:
                    if cond:
                        raise ChunkError('bracket closed inside a conditional block at ' + _where(t))
                    return k
        elif t.kind == DIRECTIVE:
            d = directive_name(t)
            if d in _IFS:
                cond.append(len(stack))
            elif d in _ELSES or d == 'endif':
                if not cond or cond[-1] != len(stack):
                    raise ChunkError('%s at %s splits a bracket pair' % (t.text, _where(t)))
                if d == 'endif':
                    cond.pop()
    raise ChunkError('bracket %s at %s is not closed' % (toks[j].text, _where(toks[j])))


def _angle_close(toks, j, hi):
    """Index of the ">" (or ">>") that closes the template bracket at j."""
    depth = 0
    while j < hi:
        t = toks[j]
        if t.kind == PUNCT:
            x = t.text
            if x == '<':
                depth += 1
            elif x == '>':
                depth -= 1
            elif x == '>>':
                depth -= 2
            elif x in _OPEN:
                j = _close(toks, j, hi)
            elif x == ';':
                break
            if depth <= 0:
                return j
        j += 1
    raise ChunkError('template bracket at %s is not closed' % _where(toks[min(j, hi - 1)]))


def _endif(toks, i, hi):
    depth = 0
    for k in range(i, hi):
        if toks[k].kind == DIRECTIVE:
            d = directive_name(toks[k])
            if d in _IFS:
                depth += 1
            elif d == 'endif':
                depth -= 1
                if depth == 0:
                    return k
    raise ChunkError('%s at %s has no #endif' % (toks[i].text, _where(toks[i])))


def _guard(toks):
    """Index of the "#ifndef X" of an include guard (only "#pragma once" may stand before it), or -1."""
    k = 0
    while k < len(toks) and toks[k].kind == DIRECTIVE and toks[k].text == '#pragma once':
        k += 1
    if len(toks) - k < 3 or not all(t.kind == DIRECTIVE for t in (toks[k], toks[k + 1], toks[-1])):
        return -1
    a, b = toks[k], toks[k + 1]
    if (directive_name(a), directive_name(b), len(a.sub), len(b.sub)) != ('ifndef', 'define', 3, 3):
        return -1
    if a.sub[2].text != b.sub[2].text:
        return -1
    try:
        if _endif(toks, k, len(toks)) != len(toks) - 1:
            return -1
    except ChunkError:
        return -1
    depth = 0
    for t in toks[k:]:
        if t.kind == DIRECTIVE:
            d = directive_name(t)
            depth += (d in _IFS) - (d == 'endif')
            if d in _ELSES and depth == 1:
                return -1
    return k


def chunk(tokens, file=''):
    """Top-level chunks of one file's tokens, in file order (see the module docstring)."""
    toks = code(tokens)
    out = []
    try:
        k = _guard(toks)
        if k >= 0:
            name = toks[k].sub[2].text
            _range(toks, 0, k, (), file, out)
            out += [Chunk('guard', toks[k:k + 1], (), file, name), Chunk('guard', toks[k + 1:k + 2], (), file, name)]
            _range(toks, k + 2, len(toks) - 1, (), file, out)
            out.append(Chunk('guard', toks[-1:], (), file, name))
        else:
            _range(toks, 0, len(toks), (), file, out)
    except RecursionError:
        out = [Chunk('unclassified', toks, (), file, note='blocks are nested too deeply for the chunker')]
    for i, c in enumerate(out):
        c.index = i
    return out


def _range(toks, lo, hi, path, file, out):
    i = lo
    while i < hi:
        try:
            i = _one(toks, i, hi, path, file, out)
        except ChunkError as e:
            out.append(Chunk('unclassified', toks[i:hi], path, file, note=str(e)))
            return


def _one(toks, i, hi, path, file, out):
    """Appends the chunk that starts at i (or the chunks of the block that starts there); returns its end."""
    t = toks[i]
    x = t.text
    if t.kind == DIRECTIVE:
        d = directive_name(t)
        if d in _IFS:
            j = _endif(toks, i, hi)
            c = Chunk('conditional', toks[i:j + 1], path, file, x)
            c.names = []
            depth, start, elem = 0, i + 1, x                    # the branches, chunked again
            for k in range(i + 1, j + 1):
                if toks[k].kind == DIRECTIVE:
                    d = directive_name(toks[k])
                    if d in _IFS:
                        depth += 1
                    elif d == 'endif' and depth:
                        depth -= 1
                    elif depth == 0 and (d in _ELSES or d == 'endif'):
                        _range(toks, start, k, path + (elem,), file, c.inner)
                        start, elem = k + 1, x + ' / ' + toks[k].text
            c.order = 1 if any(d.order for d in c.inner) else 0     # a start-up initialiser inside the block
            out.append(c)
            return j + 1
        if d in _ELSES or d == 'endif':
            raise ChunkError('%s at %s without #if' % (x, _where(t)))
        arg = t.sub[2].text if len(t.sub) > 2 else ''
        if d in _INCLUDES:
            c = Chunk('include', toks[i:i + 1], path, file, arg)
        elif d == 'pragma' and arg == 'once' and len(t.sub) == 3:
            c = Chunk('pragma_once', toks[i:i + 1], path, file)
        elif d in ('define', 'undef'):
            c = Chunk(d, toks[i:i + 1], path, file, arg)
        else:
            c = Chunk('directive', toks[i:i + 1], path, file, ('#' + d + ' ' + arg).strip())
            c.names = []
        out.append(c)
        return i + 1
    if t.kind == PUNCT and x in _CLOSERS:
        raise ChunkError('bracket %s at %s closes nothing' % (x, _where(t)))
    k = i + 1 if x == 'inline' and _t(toks, i + 1, hi) == 'namespace' else i
    if toks[k].text == 'namespace' and toks[k].kind == IDENT:
        j, inl, elems = k + 1, k != i, []
        while j < hi and toks[j].kind == IDENT and toks[j].text not in KEYWORDS:
            elems.append(('inline ' if inl else '') + toks[j].text)
            inl = False
            j += 1
            if _t(toks, j, hi) != '::':
                break
            j += 1
            if _t(toks, j, hi) == 'inline':
                inl = True
                j += 1
        if _t(toks, j, hi) == '{':
            close = _close(toks, j, hi)
            _range(toks, j + 1, close, path + tuple(elems or [('inline ' if inl else '') + '<anon>']), file, out)
            return close + 1
        if not (_t(toks, j, hi) == '=' and len(elems) == 1 and k == i):
            raise ChunkError('namespace header at %s not understood' % _where(t))
    if x == 'extern' and i + 2 < hi and toks[i + 1].kind == STRING and toks[i + 2].text == '{':
        close = _close(toks, i + 2, hi)
        _range(toks, i + 3, close, path + ('extern ' + toks[i + 1].text,), file, out)
        return close + 1
    c, end = _decl(toks, i, hi, path, file)
    out.append(c)
    return end


def _join(toks):
    out, word = '', False
    for t in toks:
        if word and t.kind in (IDENT, NUMBER):
            out += ' '
        out += t.text
        word = t.kind in (IDENT, NUMBER)
    return out


def _back_angle(toks, j, lo):
    """j is at ">" or ">>": index of the token before the matching "<" (lo - 1 if there is none)."""
    depth = 0
    while j >= lo:
        x = toks[j].text
        depth += (x == '>') + 2 * (x == '>>') - (x == '<')
        j -= 1
        if depth <= 0:
            break
    return j


def _name_before(toks, lo, p, op):
    """(qualified name, its last identifier or '') of the declarator that ends just before index p."""
    if op and op[1] == p:
        start, last = op[0], ''
    else:
        j = p - 1
        if j >= lo and toks[j].text in ('>', '>>'):
            j = _back_angle(toks, j, lo)
        if j < lo or toks[j].kind != IDENT:
            return '', ''
        start, last = j, toks[j].text
    while start - 1 >= lo:
        x = toks[start - 1].text
        if x == '~':
            start -= 1
        elif x == '::' and start - 2 >= lo:
            j = start - 2
            if toks[j].text in ('>', '>>'):
                j = _back_angle(toks, j, lo)
            if j < lo or toks[j].kind != IDENT:
                break
            start = j
        else:
            break
    return _join(toks[start:p]), last


_ALT_TOKENS = {'and', 'and_eq', 'bitand', 'bitor', 'compl', 'not', 'not_eq', 'or', 'or_eq', 'xor', 'xor_eq'}
_EXPR_WORDS = set('static_cast dynamic_cast const_cast reinterpret_cast new delete sizeof alignof typeid this throw '
                  'true false nullptr noexcept requires co_await co_yield offsetof va_arg __builtin_offsetof __uuidof __alignof '
                  '_Alignof __noop'.split()) | _ALT_TOKENS       # (offsetof and va_arg take a type: nothing in them proves)
_PARAM_PUNCT = {'*', '&', '&&', '::', '<', '>', '>>', '...', ','}
_CALLCONV = {'__cdecl', '__stdcall', '__fastcall', '__vectorcall', '__thiscall', '__clrcall'}
_NEVER_EXPR = {'const', 'volatile', 'struct', 'class', 'enum', 'union', 'register'}    # no expression starts with one
_PLAIN_TYPE = _BUILTIN | {'auto'}


def _match(toks, i):
    """Index of the bracket that closes the one at i, -1 if there is none."""
    depth = 0
    for j in range(i, len(toks)):
        if toks[j].kind == PUNCT:
            if toks[j].text in _OPEN:
                depth += 1
            elif toks[j].text in _CLOSERS:
                depth -= 1
                if depth == 0:
                    return j
    return -1


def _angle_end(toks, i):
    """Index of the ">" (or ">>") that would close a template argument list opened by the "<" at i, or -1."""
    depth, j = 0, i
    while 0 <= j < len(toks):
        t = toks[j]
        if t.kind == PUNCT:
            if t.text in _OPEN:
                j = _match(toks, j)
                if j < 0:
                    break
            else:
                depth += (t.text == '<') - (t.text == '>') - 2 * (t.text == '>>')
                if depth <= 0:
                    return j if depth == 0 else -1
        j += 1
    return -1


def _params(inner, types=()):
    """(proof, bad) for the tokens between the parentheses of "T name( ... );". types: names that are known to
    be types and nothing else ("moves" knows the types of the tree); they count like built-in type words.
    proof: one argument is something that no expression can be, so the list is a parameter list:
      - it starts with const, volatile, struct, class, enum, union or register;
      - it starts with built-in type words or auto (or a known type) and does not go on with "(" or "{"
        ("int(a)" and "int{a}" are casts as well, "int a", "int *" and "int" are not), nor with "::" or "<"
        (Type::value and Type<int>::value are expressions);
      - two names in a row outside all brackets, neither one a keyword of expressions: Foo a, Foo const &a,
        T... a ("not a" and "a and b" are expressions);
      - a name directly behind the ">" of a template argument list that is empty or holds such a proof
        itself: vector<int> v ("a < b > c" and "a < b, c > d" are comparisons as well);
      - "..." alone;
      - a parenthesised list behind a name, a built-in type word or a ")" that ends the argument and is
        proven itself: int (*cb)(int), g(int a), void(int) ("a * (int)b" is a cast, "c * (a)(int)b" too).
    bad: something stands outside the brackets that only an expression has (a literal, an operator, new,
    sizeof, a bracket at the start of an argument, "{"). Default arguments are not looked at."""
    proof = bad = False
    n, i = len(inner), 0
    start, default, prev, prev_ok = True, False, None, False        # prev_ok: prev can be the first of two names
    while i < n:
        t = inner[i]
        x, k = t.text, t.kind
        if k == PUNCT and x in _OPEN:
            j = _match(inner, i)
            if j < 0:
                return False, True
            if not default:
                if start or x == '{':
                    bad = True
                elif (x == '(' and j > i + 1 and (j + 1 == n or inner[j + 1].text in (',', '='))
                      and (prev.text == ')' or (prev.kind == IDENT and (prev.text not in KEYWORDS or prev.text in _PLAIN_TYPE)))):
                    proof = proof or _params(inner[i + 1:j], types) == (True, False)
            start, prev, prev_ok, i = False, inner[j], False, j + 1
            continue
        if k == PUNCT and x == ',':
            start, default, prev, prev_ok, i = True, False, None, False, i + 1
            continue
        j = _angle_end(inner, i) if x == '<' and prev is not None and prev.kind == IDENT and prev.text not in KEYWORDS else -1
        if default or (k == PUNCT and x == '='):        # a default argument: skipped, with what may be template brackets
            default, prev, i = True, inner[max(i, j)], max(i, j) + 1
            continue
        ok = False                                      # this token can be one of two names in a row
        if k == IDENT:
            if x in _EXPR_WORDS:
                bad = True
            elif x not in KEYWORDS or x in _PLAIN_TYPE or x in _NEVER_EXPR:
                ok = True
                if prev_ok and (x not in KEYWORDS or x in ('const', 'volatile')):
                    proof = True
                elif start and x in _NEVER_EXPR:
                    proof = True
                elif start and (x in _PLAIN_TYPE or x in types):
                    j = i + 1
                    while j < n and inner[j].kind == IDENT and (inner[j].text in _PLAIN_TYPE or inner[j].text in ('const', 'volatile')):
                        j += 1
                    if j == n or inner[j].text not in ('(', '{', '::', '<'):
                        proof = True
        elif k != PUNCT:
            bad = True                                  # a number, a string, a character, a stray byte
        elif x == '...':
            ok = True                                   # "T... name"; "name..." can be the expansion of an expression
            if start and (i + 1 == n or inner[i + 1].text == ','):
                proof = True
        elif j > i:                                     # what may be a template argument list
            ok = j == i + 1 or _params(inner[i + 1:j], types)[0]
            start, prev, prev_ok, i = False, inner[j], ok, j + 1
            continue
        elif x not in _PARAM_PUNCT:
            bad = True
        start, prev, prev_ok, i = False, t, ok, i + 1
    return proof, bad


def _protoish(inner):
    """True if the tokens between the parentheses of "T name( ... );" can only be parameters: the list is
    empty, or _params() finds a proof in it and nothing that only an expression has."""
    return not inner or _params(inner) == (True, False)


def _class_head(toks, flat, ckey, j):
    """True if the "{" at j opens the body of the class or enum whose key stands at ckey, False if it opens
    the initialiser of a variable declared with the key: struct Foo arr[] { ... }, struct Foo x { 1 }."""
    if toks[j - 1].text == ']' and toks[j - 2].text != ']':
        return False
    names = 0
    for f in flat:
        if f > ckey:
            t = toks[f]
            if t.text == ':':
                break
            names += t.kind == IDENT and t.text not in _SPEC and t.text != 'final' and toks[f - 1].text != '::'
    return names <= 1


def _paren_name(toks, h0, flat, params, op, body):
    """Index of the name inside a parenthesised declarator, if that is what the first "( ... )" of the head
    is: int (*cb)(int), int (__stdcall *cb)(int), static int (*pick())(int) { ... }. Else None."""
    a, b = params
    if (op and op[1] == a) or (body and _t(toks, b, len(toks)) != '('):
        return None
    if a > h0 and toks[a - 1].kind == IDENT and toks[a - 1].text not in KEYWORDS:
        start = a - 1                                   # "T name(": the name stands before the parenthesis
        while start - 2 >= h0 and toks[start - 1].text == '::' and toks[start - 2].kind == IDENT:
            start -= 2
        if any(f < start and toks[f].kind == IDENT and toks[f].text not in _SPEC for f in flat):
            return None
    j = a + 1
    while toks[j].text in _CALLCONV:
        j += 1
    while toks[j].kind == IDENT and toks[j].text not in KEYWORDS and toks[j + 1].text == '::':
        j += 2
    if toks[j].text not in ('*', '&', '&&', '^'):
        return None
    depth, name = 0, None
    for q in range(j, b - 1):
        t = toks[q]
        if t.kind == PUNCT:
            depth += (t.text in _OPEN) - (t.text in _CLOSERS)
        elif t.kind == IDENT and depth == 0 and t.text not in KEYWORDS and t.text not in _SPEC | _CALLCONV:
            name = q
    return name


_STD_NUMBER = re.compile(r"(?i)(?:0x[0-9a-f'.]+(?:p[+-]?[0-9']+)?|0b[01']+|[0-9']*\.?[0-9']*(?:e[+-]?[0-9']+)?)"
                         r"(?:u?l{0,2}|l{1,2}u|u?z|zu|u?i(?:8|16|32|64|128)|f(?:16|32|64|128)?|bf16)")


def _literal(toks):
    """True if the tokens are a constant expression of literals: no name, and no literal with a user-defined
    suffix (0_slot, "x"_hash, "x"s are calls of an operator function)."""
    return all(t.kind == PUNCT or t.text in _LITERAL_IDS or (t.kind == NUMBER and _STD_NUMBER.fullmatch(t.text))
               or (t.kind in (STRING, CHAR) and t.text[-1] in ('"', "'")) for t in toks)


def _decl(toks, i, hi, path, file):
    """The declaration or function definition that starts at i -> (Chunk, index after it)."""
    j = i
    while _t(toks, j, hi) == 'template':
        j = _angle_close(toks, j + 1, hi) + 1 if _t(toks, j + 1, hi) == '<' else j + 1
    h0 = j                              # first token after the template headers
    flat = []                           # indexes of the head tokens outside every bracket, before "="
    eq = params = body = cbody = op = ckey = bind = None
    groups = []                         # {...} groups of the head that are neither class nor function body
    pgroups = []                        # (...) groups of the head: parameters or initialisers
    angle, colon, comma = 0, False, False
    while True:
        if j >= hi:
            raise ChunkError('declaration at %s does not end' % _where(toks[i]))
        t = toks[j]
        x, kind, was = t.text, t.kind, angle
        if kind == DIRECTIVE:
            raise ChunkError('%s at %s inside the declaration that starts at line %d'
                             % (x, _where(t), toks[i].line))
        if kind == PUNCT:
            if x == ';':
                end = j + 1
                break
            if x in _OPEN:
                c = _close(toks, j, hi)
                if eq is None and angle == 0:
                    if x == '(':
                        if not (j > h0 and toks[j - 1].text in _NONPARAM):
                            params = params or (j, c + 1)
                            pgroups.append((j, c + 1))
                    elif x == '{':                      # a comma after the parameters: declarators, no function
                        if params is not None and not comma and (not colon or toks[j - 1].text in (')', '}')):
                            body, end = (j, c + 1), c + 1
                            while _t(toks, end, hi) == 'catch':         # function-try-block
                                end = _close(toks, _close(toks, end + 1, hi) + 1, hi) + 1
                            break
                        if params is None and ckey is not None and cbody is None and _class_head(toks, flat, ckey, j):
                            cbody = (j, c + 1)
                        else:
                            groups.append((j, c + 1))
                    elif bind is None and params is None and j > h0:    # auto [a, b] = ...: a structured binding
                        k = j - 1
                        while k > h0 and toks[k].text in ('&', '&&'):
                            k -= 1
                        if toks[k].text == 'auto':
                            bind = (j, c + 1)
                j = c + 1
                continue
            if x in _CLOSERS:
                raise ChunkError('bracket %s at %s closes nothing' % (x, _where(t)))
            if eq is None:
                if x == '=' and angle == 0:
                    eq = j
                elif x == ',' and angle == 0 and params is not None and not colon:
                    comma = True
                elif x == '<' and j > h0 and toks[j - 1].kind == IDENT:
                    angle += 1
                elif x == '>' and angle:
                    angle -= 1
                elif x == '>>' and angle:
                    angle = max(0, angle - 2)
                elif x == ':' and params is not None and angle == 0:
                    colon = True                                        # constructor initialisers follow
        elif kind == IDENT and eq is None and angle == 0:
            if x == 'operator':
                s0, j = j, j + 1
                y = _t(toks, j, hi)
                if y in ('(', '['):
                    j += 2
                elif y in ('new', 'delete'):
                    j += 3 if _t(toks, j + 1, hi) == '[' else 1
                elif j < hi and toks[j].kind == PUNCT:
                    j += 1
                else:                                                   # conversion, literal operator
                    while j < hi and toks[j].text not in ('(', ';', '{'):
                        j += 1
                op = (s0, j)
                continue
            if x in _CLASS_KEYS and params is None and ckey is None:
                ckey = j
        if eq is None and was == 0 and angle == 0:
            flat.append(j)
        j += 1

    lim = params[0] if params else cbody[0] if cbody else end
    spec = {toks[f].text for f in flat if f < lim and toks[f].kind == IDENT}
    first = _t(toks, h0, hi)
    c = Chunk('variable', toks[i:end], path, file)
    c.head = spec
    c.internal = 'static' in spec or any('<anon>' in e for e in path)
    name = last = ''
    inside = None                       # the name stands inside the first parentheses: (*cb)(int)
    if params:
        inside = _paren_name(toks, h0, flat, params, op, body)
        if inside is not None:
            name = last = toks[inside].text
        else:
            name, last = _name_before(toks, h0, params[0], op)
            if op and op[1] == params[0] and '::' not in name:
                last = name                             # a free operator function: "operator<" is its name
        c.params = (params[0] - i, params[1] - i)
    if body:
        c.kind, c.name, c.names = 'function', name, [last] if last else []
        c.body = (body[0] - i, body[1] - i)
    elif end - i == 1:
        c.kind = 'empty'
    elif first in ('typedef', 'using', 'namespace', 'static_assert'):
        ids = [toks[f].text for f in flat if toks[f].kind == IDENT]
        if first == 'typedef':
            c.kind, c.name = 'typedef', last if params else (ids[-1] if ids else '')
            if params and toks[params[0] + 1].text in ('*', '&', '&&', '^'):    # typedef void (*name)(int);
                c.name = next((t.text for t in toks[params[0] + 1:params[1] - 1] if t.kind == IDENT), '')
        elif first == 'using' and _t(toks, h0 + 1, hi) == 'namespace':
            c.kind, c.name = 'using_directive', _join(toks[h0:end - 1])
        elif first == 'using':
            c.kind, c.name = 'using', _t(toks, h0 + 1, hi) if eq is not None else (ids[-1] if ids else '')
        elif first == 'namespace':
            c.kind, c.name = 'namespace_alias', _t(toks, h0 + 1, hi)
        else:
            c.kind = 'static_assert'
        c.names = [c.name] if c.name and c.kind != 'using_directive' else []
    else:
        tname = ''
        if ckey is not None:                                            # name after struct/class/union/enum
            for f in flat:
                if f > ckey and (toks[f].text == ':' or (cbody and f > cbody[0])):
                    break
                if f > ckey and toks[f].kind == IDENT and toks[f].text not in _SPEC:
                    tname = toks[f].text
                    break
        after = [f for f in flat if cbody is None or f >= cbody[1]]     # the declarators
        rest = [toks[f].text for f in flat if ckey is not None and f > ckey]
        if rest[:1] and rest[0] in ('class', 'struct'):
            rest = rest[1:]
        while rest[1:2] == ['::']:
            rest = rest[2:]
        if cbody and not after and eq is None:
            c.kind, c.name, c.names = 'type', tname, [tname] if tname else []
            if toks[ckey].text == 'enum':
                c.names += _enumerators(toks, cbody)
            elif not tname:                             # an anonymous union: its members are names of this scope
                members = []
                _range(toks, cbody[0] + 1, cbody[1] - 1, path, file, members)
                c.names = [n for m in members for n in m.names]
        elif (ckey == h0 and not cbody and eq is None and not params and not groups and len(rest) >= 1
              and (len(rest) == 1 or (rest[1] == ':' and toks[ckey].text == 'enum'))):
            c.kind, c.name, c.names = 'type_decl', tname, [tname]
        elif inside is not None and toks[inside + 1].text == '(':       # int (*pick())(int);
            c.kind, c.name, c.names = 'prototype', name, [name]
        elif params and inside is None:                                 # T name(args);
            inits = [toks[a + 1:b - 1] for a, b in pgroups]
            if params[0] - 1 == h0 and toks[h0].kind == IDENT and toks[h0].text not in KEYWORDS:
                c.kind, c.name, c.names, c.order = 'declaration', name, [name], 1       # NAME(args); a macro call
            elif all(_protoish(x) for x in inits) or (
                    'void' in spec and '*' not in [toks[f].text for f in flat if f < lim]):
                c.kind, c.name, c.names = 'prototype', name, [last] if last else []
                if not op:                              # int f(int), g(int);
                    ids = [[f for f in s if toks[f].kind == IDENT] for s in _declarators(toks, after)]
                    c.names = [toks[x[-1]].text for x in ids if x]
            else:                                       # prototype or variable: taken for a variable
                _variable(c, toks, i, end, after, eq, groups + pgroups, spec, '')
                c.kind = 'variable' if all(_literal(x) for x in inits) else 'declaration'
        else:
            _variable(c, toks, i, end, after, eq, groups, spec, tname if cbody else '',
                      name if inside is not None else '', bind)
            if cbody and toks[ckey].text == 'enum':
                c.names += _enumerators(toks, cbody)
    return c, end


def _enumerators(toks, cbody):
    out, j, want = [], cbody[0] + 1, True
    while j < cbody[1] - 1:
        t = toks[j]
        if t.kind == PUNCT and t.text in _OPEN:
            j = _close(toks, j, cbody[1])
        elif t.text == ',':
            want = True
        elif want and t.kind == IDENT:
            out.append(t.text)
            want = False
        j += 1
    return out


def _declarators(toks, head):
    """The head (indexes of its tokens outside brackets) split at the commas between declarators."""
    segs = [[]]
    for f in head:
        if toks[f].text == ',':
            segs.append([])
        elif toks[f].text != ';':
            segs[-1].append(f)
    return segs


def _variable(c, toks, i, end, head, eq, groups, spec, tname, ptrname='', bind=None):
    """Fills in a variable chunk: names, linkage, initialisation class, type name. groups: the brackets
    that hold initialisers; ptrname: the name of a first declarator in parentheses, (*name)(int); bind:
    the brackets of a structured binding."""
    segs = _declarators(toks, head)
    names, later, pointers = [], set(), True
    for n, s in enumerate(segs):
        ids = [f for f in s if toks[f].kind == IDENT]
        if n == 0 and ptrname:
            names.append(ptrname)
        elif n == 0 and bind:
            names += [t.text for t in toks[bind[0] + 1:bind[1] - 1] if t.kind == IDENT]
            pointers = False
        elif ids:
            names.append(toks[ids[-1]].text)
            pointers = pointers and '*' in [toks[f].text for f in s]
    if eq is not None:                                  # declarators after the first "="
        j, want, star = eq + 1, False, False
        while j < end - 1:
            t = toks[j]
            if t.kind == PUNCT and t.text in _OPEN:
                j = _close(toks, j, end)
            elif t.text == ',':
                want, star = True, False
            elif want and t.text == '*':
                star = True
            elif want and t.kind == IDENT and t.text not in KEYWORDS:
                names.append(t.text)
                later.add(j)
                pointers, want = pointers and star, False
            j += 1
    first = segs[0]
    name_at = max((f for f in first if toks[f].kind == IDENT), default=end)
    c.scoped = name_at < end and toks[name_at - 1].text == '::'
    while toks[name_at - 1].text == '::' and name_at - 2 in first and toks[name_at - 2].kind == IDENT:
        name_at -= 2                                    # int S::count: S is not the type
    tids = [toks[f].text for f in first if f < name_at and toks[f].kind == IDENT and toks[f].text not in _SPEC]
    builtin = bool(tids) and all(x in _BUILTIN for x in tids) and not tname
    c.type_name = tname or next((x for x in tids if x not in _BUILTIN), '')
    if c.type_name and not tname:                       # std :: string -> std::string
        f = next(f for f in first if toks[f].text == c.type_name)
        while _t(toks, f + 1, end) == '::' and toks[f + 2].kind == IDENT and f + 2 in first:
            c.type_name += '::' + toks[f + 2].text
            f += 2
    init = [t for a, b in groups for t in toks[a + 1:b - 1]]
    if eq is not None:
        init += [toks[j] for j in range(eq + 1, end - 1) if j not in later]
    has_init = eq is not None or bool(groups)
    c.names = ([tname] if tname else []) + names
    c.name = names[0] if names else tname
    if 'extern' in spec and not has_init:
        c.kind = 'extern_decl'
        return
    if 'constexpr' in spec or 'constinit' in spec:
        c.order = 0
    elif has_init and not _literal(init):
        c.order = 1
    else:
        c.order = 0 if builtin or (pointers and names) else 2
    if 'extern' not in spec and 'inline' not in spec:
        texts = [toks[f].text for f in first]
        ptr = max((k for k, x in enumerate(texts) if x in ('*', '&', '&&')), default=-1)
        if 'constexpr' in spec or ('const' in texts[ptr + 1:] and '&' not in texts and '&&' not in texts):
            c.internal = c.const = True


_DECL_WORDS = _BUILTIN | set('const volatile static auto struct class enum union typename constexpr constinit '
                             'register thread_local mutable'.split())


def _typeish(t):
    """True if a name directly after token t can only be a declarator: "Foo n", "int n", "T<x> n"."""
    return t.text in ('>', '>>') or (t.kind == IDENT and (
        t.text not in KEYWORDS or t.text in _BUILTIN or t.text == 'auto'))


def _declares(toks, s, p):
    """True if the identifier at p is declared by the statement that starts at s: "T n", "T<a, b> n =",
    "T a = 1, n". Pointers and references are not recognised (so they stay mentions)."""
    if p + 1 >= len(toks) or toks[p + 1].text not in ('=', ';', ',', '[', '{', '('):
        return False
    q, angle, prev = None, 0, None
    for j in range(s, p + 1):                           # the type, up to the first declarator
        t = toks[j]
        x = t.text
        if angle:
            angle += (x == '<') - (x == '>') - 2 * (x == '>>')
            if angle < 0 or not (t.kind in (IDENT, NUMBER) or x in ('<', '>', '>>', ',', '::', '*', '&')):
                return False
        elif t.kind == IDENT:
            if x in KEYWORDS and x not in _DECL_WORDS:
                return False
            if x not in KEYWORDS and prev is not None and _typeish(prev):
                q = j
                break
        elif x == '<' and prev is not None and prev.kind == IDENT and prev.text not in KEYWORDS:
            angle = 1
        elif x != '::':
            return False
        prev = t
    if q is None or q == p:
        return q is not None
    if toks[p - 1].text != ',':                         # a later declarator: no bare "<" or ">" before it
        return False
    depth = 0
    for t in toks[q + 1:p - 1]:
        if t.kind == PUNCT:
            depth += (t.text in _OPEN) - (t.text in _CLOSERS)
            if depth == 0 and t.text in ('<', '>', '>>', ';'):
                return False
    return depth == 0


def free_mention(c, n):
    """True unless every mention of n in the chunk is a member access (.n, ->n) or stands in the scope of a
    parameter or a block-scope variable n of the chunk. Errs on the side of True: declarations in for/if
    heads, pointers, references and structured bindings are not recognised, a directive in the chunk or
    "::n" makes it True."""
    toks = c.tokens
    occ = [i for i, t in enumerate(toks) if t.kind == IDENT and t.text == n
           and (i == 0 or toks[i - 1].text not in ('.', '->'))]
    if not occ:
        return any(t.kind == DIRECTIVE and n in {s.text for s in t.sub} for t in toks)
    if any(t.kind == DIRECTIVE for t in toks) or any(i and toks[i - 1].text == '::' for i in occ):
        return True
    if c.params:                                        # a parameter covers everything after its declaration
        a, b = c.params
        inside = [i for i in occ if a < i < b]
        if len(inside) == 1:
            i = inside[0]
            depth, eq = 0, False
            for t in toks[a + 1:i]:
                if t.kind == PUNCT:
                    depth += (t.text in _OPEN) - (t.text in _CLOSERS)
                    if depth == 0 and t.text in (',', '='):
                        eq = t.text == '='
            if (depth == 0 and not eq and toks[i + 1].text in (',', ')', '=', '[')
                    and (_typeish(toks[i - 1]) or toks[i - 1].text in ('*', '&', '&&'))):
                return occ[0] < a
    blocks, depth, stmt, at = [], 0, 0, set(occ)        # blocks: [n is declared in it, bracket depth outside]
    for i, t in enumerate(toks):
        x = t.text
        if t.kind == PUNCT:
            if x == '{':
                blocks.append([False, depth])
                depth, stmt = 0, i + 1
            elif x == '}':
                if blocks:
                    depth = blocks.pop()[1]
                stmt = i + 1
            elif x == '(' or x == '[':
                depth += 1
            elif x == ')' or x == ']':
                depth -= 1
            elif x == ';' and depth == 0:
                stmt = i + 1
        elif i in at and not any(b[0] for b in blocks):
            if not (blocks and depth == 0 and _declares(toks, stmt, i)):
                return True
            blocks[-1][0] = True
    return False


# --------------------------------------------------------------------------------------- files and report

class Usage(Exception):
    pass


class Source:
    def __init__(self, key, rel, path, data=None):
        self.key, self.rel, self.path = key, rel, path
        if data is None:
            with open(path, 'rb') as f:
                data = f.read()
        self.data = data
        self.tokens, self.issues = lex(self.data, rel)
        self.code = code(self.tokens)
        self.comments = [t for t in self.tokens if t.kind == COMMENT]
        self._chunks = self._occ = None

    @property
    def chunks(self):
        if self._chunks is None:
            self._chunks = chunk(self.code, self.key)
        return self._chunks

    @property
    def occ(self):
        """occurrences() of the file: (identifiers a map may rename, True if the braces do not match)."""
        if self._occ is None:
            self._occ = occurrences(self.tokens)
        return self._occ


class Files(dict):
    """{relative path: Source} of a tree, or of one file (keyed by its base name). other: {relative path:
    path} of the files of the tree without a C/C++ extension (compared as bytes, never lexed); dots: the
    directories that were skipped because their name starts with a dot."""

    def __init__(self):
        super().__init__()
        self.other, self.dots, self.included = {}, [], None


def load(path):
    out = Files()
    if os.path.isdir(path):
        for d, dirs, files in os.walk(path):
            out.dots += [os.path.relpath(os.path.join(d, x), path).replace(os.sep, '/') for x in dirs if x[:1] == '.']
            dirs[:] = sorted(x for x in dirs if x[:1] != '.')
            for f in sorted(files):
                p = os.path.join(d, f)
                rel = os.path.relpath(p, path).replace(os.sep, '/')
                if os.path.splitext(f)[1].lower() in SOURCE_EXT:
                    out[rel] = Source(rel, rel, p)
                else:
                    out.other[rel] = p
        return out
    if os.path.isfile(path):
        out[os.path.basename(path)] = Source(os.path.basename(path), os.path.basename(path), path)
        return out
    raise Usage('no such file or directory: ' + path)


def load_pair(old, new):
    if os.path.isdir(old) != os.path.isdir(new):
        raise Usage('OLD and NEW must be two files or two directories')
    a, b = load(old), load(new)
    if not a and not b:
        raise Usage('no C/C++ file in OLD and none in NEW (extensions: %s)' % ' '.join(sorted(SOURCE_EXT)))
    if os.path.isfile(old) and list(a) != list(b):          # two single files are a pair whatever their names
        (name,), (src,) = list(a), list(b.values())
        src.key = name
        b.clear()
        b[name] = src
    for label, side in (('OLD', a), ('NEW', b)):
        for d in side.dots:
            print('skipped in %s: %s/ (a directory whose name starts with a dot)' % (label, d))
    return a, b


def _bytes(path):
    with open(path, 'rb') as f:
        return f.read()


def _fs(text):
    """A name written in a source file (bytes, seen as Latin-1) as the file system spells it (/utf-8)."""
    try:
        return text.encode('latin-1').decode('utf-8')
    except (UnicodeDecodeError, UnicodeEncodeError):
        return text


def _header_names(tokens):
    """The header-name sub-tokens of the #include directives among the tokens."""
    return [h for t in tokens if t.kind == DIRECTIVE and directive_name(t) in _INCLUDES for h in t.sub if h.kind == HEADER]


def included_others(side):
    """{relative path: Source} of the files without a C/C++ extension that an #include names, in a lexed file
    or in another such file. The compiler reads them, so their macros count and a change in them can be a
    change of code. Matched by base name (rather one too many); lexed here, for their directives."""
    if side.included is None:
        by = defaultdict(list)
        for rel in side.other:
            by[rel.rsplit('/', 1)[-1].lower()].append(rel)
        side.included, todo = {}, list(side.values())
        while todo and by:
            for h in _header_names(todo.pop().code):
                for rel in by.pop(_fs(h.text[1:-1]).replace('\\', '/').rsplit('/', 1)[-1].strip(_BLANKS).lower(), ()):
                    side.included[rel] = Source(rel, rel, side.other[rel])
                    todo.append(side.included[rel])
    return side.included


def other_files(rep, old, new):
    """The files without a C/C++ extension: by relative path, byte for byte."""
    same = 0
    for rel in sorted(old.other.keys() | new.other.keys()):
        if rel not in old.other or rel not in new.other:
            rep.diff('ONLY IN %s: %s (not a C/C++ file)' % ('OLD' if rel in old.other else 'NEW', rel))
        elif _bytes(old.other[rel]) != _bytes(new.other[rel]):
            rep.diff('DIFFERENT %s: not a C/C++ file for the tool, compared byte for byte' % rel)
        else:
            same += 1
    if same:
        print('other files (no C/C++ extension, not lexed): %d byte-identical' % same)


class Report:
    def __init__(self):
        self.diffs = 0

    def diff(self, msg):
        self.diffs += 1
        print(msg)

    def finish(self, what):
        if self.diffs:
            print('TOKDIFF: DIFFERENT (%d difference%s; %s)' % (self.diffs, 's' * (self.diffs != 1), what))
            return 1
        print('TOKDIFF: IDENTICAL (%s)' % what)
        return 0


def _names(values):
    return {n for v in values or () for n in v.split(',') if n}


def _show(text, width=60):
    text = text.encode('latin-1', 'replace').decode('utf-8', 'replace').replace('\n', '\\n')
    return text if len(text) <= width else text[:width - 3] + '...'


def _plural(n, word):
    return '%d %s%s' % (n, word, 's' * (n != 1))


_POSITIONAL = {'__LINE__', '__FILE__', '__COUNTER__', 'source_location', '__builtin_LINE', '__builtin_FILE',
               '__builtin_COLUMN', '__builtin_FUNCTION'}
_NAMED = {'__FUNCTION__', '__func__', '__FUNCSIG__', '__FUNCDNAME__', '__PRETTY_FUNCTION__', 'typeid'}
_RENAMED_IN = {'define', 'undef', 'if', 'ifdef', 'ifndef', 'elif', 'elifdef', 'elifndef', 'error', 'warning'} | _INCLUDES
_W_POS = 'its value follows its position'
_W_POSM = 'a macro whose value follows the position of its use (__LINE__, __FILE__, ... in its body)'
_W_STR = 'a macro that turns its arguments into a string (# operator, assert): blanks and names in them show'
_PRAGMA_WORDS = ('__pragma', '_Pragma')
_W_PASTE = 'a macro that pastes its arguments into a name (## operator): a renamed argument builds another name'
_W_MOVED = ('a macro that pastes its arguments into a name (## operator): the tool does not see the name it builds, so it '
            'cannot tell whether the chunk that uses the macro still reaches the same declaration')


def _macro_sets(sides):
    """The macros of the compared files -> (the names that can reach a "#" operator, directly or through
    another macro (assert is one), those that can reach "##", those that can reach __LINE__ and the like,
    those that can reach __pragma( ) or _Pragma( ))."""
    bodies = defaultdict(set)
    strz, paste = {'assert'}, set()
    for side in sides:
        for src in list(side.values()) + list(included_others(side).values()):   # (a macro of an included m.inc counts)
            for t in src.code:
                if t.kind == DIRECTIVE and directive_name(t) == 'define' and len(t.sub) > 2:
                    name, body = t.sub[2].text, {x.text for x in t.sub[3:]}
                    bodies[name] |= body
                    if len(t.sub) > 3 and t.sub[3].text == '(' and not t.sub[3].ws and body & {'#', '%:'}:
                        strz.add(name)
                    if body & {'##', '%:%:'}:
                        paste.add(name)

    def grow(seed):
        while True:
            more = {name for name, body in bodies.items() if body & seed} - seed
            if not more:
                return seed
            seed |= more
    return grow(strz), grow(paste), grow(set(_POSITIONAL)) - _POSITIONAL, grow(set(_PRAGMA_WORDS)) - set(_PRAGMA_WORDS)


def _hazards(src, strz, paste, posm, rename, moves=False):
    for t in src.code:
        if t.kind == IDENT:
            x = t.text
            if x in _POSITIONAL:
                yield x, t, _W_POS
            elif x in posm:
                yield x, t, _W_POSM
            elif x in strz:                             # also without "(": it may be handed to another macro
                yield x, t, _W_STR
            elif (rename or moves) and x in paste:
                yield x, t, _W_PASTE if rename else _W_MOVED
        elif t.kind == DIRECTIVE:
            d = directive_name(t)
            for n, s in enumerate(t.sub[1:], 1):
                x = s.text
                if s.kind != IDENT:
                    if rename and d == 'define' and x in ('##', '%:%:'):
                        yield '##', t, 'token pasting can build a name the map does not see'
                elif x in _POSITIONAL:
                    yield x, t, _W_POS
                elif d == 'define' and n == 2:          # the macro that is defined here: not a use
                    pass
                elif x in posm and d != 'define':
                    yield x, t, _W_POSM
                elif x in strz and (rename or d == 'pragma'):
                    yield x, t, 'a macro that turns its arguments into a string, in a #%s%s' % (
                        d, ' (compared without its blanks)' * (d == 'pragma'))
                elif (rename or moves) and x in paste:
                    yield x, t, _W_PASTE if rename else _W_MOVED


def _rename_hazards(note, old, lookup, strz, paste, prag):
    """What only a rename has to fear. Looked for in every file of OLD, changed or not."""
    if not any((t.text, ctx) in lookup for src in old.values() for t, ctx, _, _ in src.occ[0]):
        return
    renamed = {name for name, _ in lookup}
    defined = {t.sub[2].text for src in old.values() for t in src.code
               if t.kind == DIRECTIVE and directive_name(t) == 'define' and len(t.sub) > 2}
    builders = sorted((strz - {'assert'}) | paste)
    split = {n for n in renamed if len({lookup[n, c].new if (n, c) in lookup else n for c in CONTEXTS}) > 1}
    headers = defaultdict(list)                         # base name of every #include -> where

    def pragma_word(s, what, at):       # a renamed name inside a pragma, also inside a string: push_macro("NAME")
        for n in ([s.text] if s.kind == IDENT else _IDENT.findall(s.text) if s.kind == STRING else ()):
            if n in renamed:
                note(n, 'the name also stands in %s%s: there it may be a word of the pragma (pack(push)) or name the '
                     'renamed macro (push_macro("NAME"))' % (what, '' if 'renamed' in what else ', where the tool does not rename'),
                     'OLD', at)
    words = prag | set(_PRAGMA_WORDS)
    for key in sorted(old):
        src = old[key]
        inside, handed = _in_pragma(src.code), _in_pragma(src.code, prag) if prag else ()
        for t in src.code:
            if t.kind == IDENT and t.text in _NAMED:
                note(t.text, 'its value holds the name of a function or a type, which a rename changes', 'OLD', t)
            elif id(t) in inside:
                pragma_word(t, '__pragma( ) or _Pragma( )', t)
            elif id(t) in handed:
                pragma_word(t, 'the arguments of a macro that hands them to __pragma( ) or _Pragma( ), and there it is renamed', t)
            elif t.kind == DIRECTIVE:
                d = directive_name(t)
                inside_d = _in_pragma(t.sub, words) if any(s.text in words for s in t.sub) else ()
                for s in t.sub[2 if d else 1:]:
                    if s.kind == HEADER:
                        headers[s.text[1:-1].replace('\\', '/').rsplit('/', 1)[-1].lower()].append(t)
                    elif id(s) in inside_d:
                        pragma_word(s, '__pragma( ) or _Pragma( ) in a #%s' % d, t)
                    elif d == 'pragma' and s.kind == STRING:
                        pragma_word(s, 'a string of a #pragma', t)
                    elif s.kind != IDENT:
                        continue
                    elif s.text in _NAMED:
                        note(s.text, 'its value holds the name of a function or a type, which a rename changes', 'OLD', t)
                    elif d not in _RENAMED_IN and s.text in renamed:
                        note(s.text, 'the name also stands in a #%s, where the tool does not rename: there it may be a '
                             'word of the directive (pack(push)) or the renamed name itself' % (d or 'line directive'), 'OLD', t)
        occ, unbalanced = src.occ
        spans = None
        for t, ctx, parent, inclass in occ:
            if (t.text, ctx) not in lookup and t.text not in split:
                continue
            if parent is not None:
                d = directive_name(parent)
                # a parameter of the macro is renamed like every other name; after "." it would get the field's name
                if t.text in split and (ctx == 'member') == (d == 'define' and t.text in _macro_params(parent)):
                    note(t.text, 'the map renames it as a field and as another name differently, and here it stands in a #%s: '
                         'where the macro is used a plain mention may be the field, and a macro parameter after "." or '
                         '"->" is no field' % d, 'OLD', parent)
                if (t.text, ctx) not in lookup:
                    continue
                if d == 'define':
                    if builders and t is not parent.sub[2]:
                        note(parent.sub[2].text, 'the body of this macro holds a renamed name, and the compared files '
                             'have macros that turn arguments into strings or paste them (%s): what they build from '
                             'it can change' % ', '.join(builders[:4]), 'OLD', parent)
                elif d not in ('error', 'warning') and t.text not in defined:
                    note(t.text, 'it stands in a #%s, but no compared file defines it: a macro of that name from the '
                         'compiler options or from a header outside the compared files is not renamed' % d, 'OLD', parent)
            elif t.text in split and ctx == 'other':
                if spans is None:       # members defined outside their class (P::get() { }, int P::total = ...),
                    # perhaps through a macro in the head (METHOD(P, get) { }); damage
                    spans = [(c.tokens[0].start, c.tokens[-1].end) for c, _ in _flat(src.chunks)
                             if c.kind == 'unclassified' or c.scoped or '::' in c.name or not defined.isdisjoint(c.head)]
                if inclass or unbalanced or any(a <= t.start < b for a, b in spans):
                    note(t.text, 'the map renames it as a field and as another name differently, and here a plain '
                         'mention stands inside a class, in the definition of a member function or of a static '
                         'member (or behind a macro that may make it one), after "::" or in code whose braces do '
                         'not match: the tool cannot tell which one is meant', 'OLD', t)
    for rel in sorted(old.other):
        for t in headers.get(rel.rsplit('/', 1)[-1].lower(), ())[:1]:
            note(rel, 'a file without a C/C++ extension that is included (%s): the tool does not rename in it'
                 % _where(t), 'OLD', t)


def preflight(rep, old, new, allow, ren=None, moves=False):
    """Reports what cannot be judged: lexer issues, and position- or whitespace-dependent code in files that
    are not byte-identical on both sides. ren: (rules, lookup) for the rename commands, which have more to
    fear; there a hazard under its new name is the hazard of the old name. moves: a use of a pasting macro
    is reported in every file as soon as one file differs (the declaration it reaches may have moved)."""
    for label, side in (('OLD', old), ('NEW', new)):
        for k in sorted(side):
            for f, line, msg in side[k].issues:
                rep.diff('CANNOT JUDGE %s %s:%d: %s' % (label, f, line, msg))
    strz, paste, posm, prag = _macro_sets((old, new))
    back = {r.new: r.old for r in ren[0]} if ren else {}
    found = defaultdict(list)

    def note(name, why, label, t):
        if label == 'NEW':
            name = back.get(name, name)
        if name not in allow:
            found[name, why].append('%s %s' % (label, _where(t)))
    moves = moves and (old.keys() != new.keys() or any(old[k].data != new[k].data for k in old))
    for label, side, other in (('OLD', old, new), ('NEW', new, old)):
        for k in sorted(side):
            same = k in other and other[k].data == side[k].data
            if same and not moves:
                continue
            for name, t, why in _hazards(side[k], strz, paste, posm, ren is not None, moves):
                if not same or why is _W_MOVED:
                    note(name, why, label, t)
    if ren:
        _rename_hazards(note, old, ren[1], strz, paste, prag)
    for (name, why), places in sorted(found.items()):
        rep.diff('CANNOT JUDGE %s: %s. %s: %s%s. Accept with --allow-hazard %s' % (
            name, why, _plural(len(places), 'place'), ', '.join(places[:5]), ', ...' * (len(places) > 5), name))


def show_diff(ot, ok, nt, nk, limit, indent='  '):
    """Prints where the key lists ok and nk differ; ot and nt are the tokens behind them."""
    i, n = 0, min(len(ok), len(nk))
    while i < n and ok[i] == nk[i]:
        i += 1
    a, b = len(ok), len(nk)
    while a > i and b > i and ok[a - 1] == nk[b - 1]:
        a, b = a - 1, b - 1
    if (a - i) * (b - i) <= 250000:
        sm = difflib.SequenceMatcher(None, ok[i:a], nk[i:b], autojunk=False)
        ops = [(i + i1, i + i2, i + j1, i + j2) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != 'equal']
    else:
        ops = [(i, a, i, b)]                # ponytail: one hunk for a huge changed region, no alignment inside

    def side(label, toks, lo, hi):
        at = toks[lo] if lo < len(toks) else None
        where = '%s:%d:%d' % (at.file, at.line, at.col) if at else '%s: end of file' % (toks[-1].file if toks else '')
        mid = [_show(t.text, 40) for t in toks[lo:min(hi, lo + 12)]] + ['...'] * (hi - lo > 12)
        print('%s%s %-28s %s --> %s <-- %s' % (
            indent, label, where, ' '.join(_show(t.text, 40) for t in toks[max(0, lo - 4):lo]),
            ' '.join(mid) or '(nothing)', ' '.join(_show(t.text, 40) for t in toks[hi:hi + 3])))

    for i1, i2, j1, j2 in ops[:limit]:
        side('OLD', ot, i1, i2)
        side('NEW', nt, j1, j2)
        if ''.join(k[1] for k in ok[i1:i2]) == ''.join(k[1] for k in nk[j1:j2]):
            print(indent + '    same characters, other token boundaries (">>" is never equal to "> >")')
    if len(ops) > limit:
        print('%s... and %s' % (indent, _plural(len(ops) - limit, 'more place')))


def comment_diff(rep, olds, news, ignore, regexes, where):
    """Prints the comments removed and added (multisets). They count for the verdict unless ignore is set;
    with regexes a removal must match one of them and nothing may be added."""
    co, cn = Counter(t.text for t in olds), Counter(t.text for t in news)
    removed, added = co - cn, cn - co
    for label, bag, side, toks in (('removed', removed, 'OLD', olds), ('added', added, 'NEW', news)):
        first = {t.text: t for t in list(toks)[::-1]}
        for text, count in bag.items():
            t = first[text]
            bad = (not ignore or (regexes and (label == 'added' or not any(r.search(text) for r in regexes))))
            line = 'comment %s %s%dx  %s %s  %s' % (label, where, count, side, _where(t), _show(text, 110))
            if bad:
                rep.diff(line + ('   <-- not allowed' if ignore else ''))
            else:
                print(line)
    return sum(removed.values()), sum(added.values())


# ------------------------------------------------------------------------------------------------- rename

CONTEXTS = ('member', 'decl', 'other')
_RULE_KINDS = {'all': CONTEXTS, 'member': ('member',), 'nonmember': ('decl', 'other'),
               'field': ('member', 'decl'), 'nonfield': ('other',)}
_NO_FIELD = {'typedef', 'using', 'friend', 'template', 'static_assert'}     # statements that declare no field


class Rule:
    def __init__(self, kind, old, new, line):
        self.kind, self.old, self.new, self.line, self.count = kind, old, new, line, 0
        self.ctxs = _RULE_KINDS[kind]

    def __str__(self):
        return '%s%s %s' % ('' if self.kind == 'all' else self.kind + ' ', _show(self.old), _show(self.new))


def parse_map(path):
    try:
        with open(path, 'rb') as f:
            data = f.read()
    except OSError as e:
        raise Usage('cannot read the map: %s' % e)
    rules = []
    # Lines and words are split as bytes, at ASCII white space only: str.split() takes 0x85 and 0xA0 for white
    # space, and those are bytes of UTF-8 letters. The words are the same Latin-1 view of the bytes as the tokens.
    for no, line in enumerate(data[3 if data.startswith(b'\xef\xbb\xbf') else 0:].split(b'\n'), 1):
        w = [x.decode('latin-1') for x in line.split(b'#')[0].split()]
        if not w:
            continue
        if len(w) == 3 and w[0] in _RULE_KINDS and w[0] != 'all':
            rules.append(Rule(w[0], w[1], w[2], no))
        elif len(w) == 2 and (w[0] == 'all' or w[0] not in _RULE_KINDS):   # "member x": a forgotten word, not a rule
            rules.append(Rule('all', w[0], w[1], no))
        else:
            raise Usage('%s:%d: expected "Old New" or "member|nonmember|field|nonfield Old New"' % (path, no))
    if not rules:
        raise Usage('%s: no rules' % path)
    return rules


def _in_pragma(toks, words=_PRAGMA_WORDS):
    """The ids of the tokens inside the parentheses of __pragma( ... ) and _Pragma( ... ), or behind another
    name of words."""
    out, i, n = set(), 0, len(toks)
    while i < n:
        if toks[i].kind == IDENT and toks[i].text in words and i + 1 < n and toks[i + 1].text == '(':
            depth, i = 1, i + 2
            while i < n and depth:
                if toks[i].kind == PUNCT:
                    depth += (toks[i].text == '(') - (toks[i].text == ')')
                if depth:
                    out.add(id(toks[i]))
                i += 1
        else:
            i += 1
    return out


def _macro_params(t):
    """The parameter names of the function-like macro that the #define directive t defines."""
    out, sub = set(), t.sub
    if len(sub) > 3 and sub[3].text == '(' and not sub[3].ws:
        for x in sub[4:]:
            if x.text == ')':
                break
            if x.kind == IDENT:
                out.add(x.text)
    return out


def _class_open(toks, i):
    """True if the "{" at i opens the body of a struct, class or union (looking back over its head)."""
    for j in range(i - 1, max(-1, i - 200), -1):
        t = toks[j]
        if t.kind == DIRECTIVE or (t.kind == PUNCT and t.text in (';', '{', '}', '(', ')', '=')):
            return False
        if t.kind == IDENT and t.text in ('struct', 'class', 'union'):
            return not (j and toks[j - 1].text == 'enum')
    return False


def occurrences(tokens):
    """-> (list, unbalanced). The list has (identifier token, context, its directive or None, in class) for
    every identifier that a map may rename: not in a comment or a literal, not a header name, not inside
    __pragma( ) or _Pragma( ), and of the directives only in #define, #undef, the #if family and a computed
    #include.
    context: 'member' after "." or "->"; 'decl' for the declarator of a data member, directly in the body
    of a struct, class or union ("int a, *b = 0, c[3];", also a mem-initialiser "b{1}"); 'other' elsewhere.
    in class: an 'other' token inside a class body or after "::", where a plain name may be a member.
    unbalanced: the braces of the file do not match, so "in a class body" is not reliable."""
    toks = [t for t in tokens if t.kind != COMMENT]
    out, frames, inclass, unbalanced, prev = [], [], 0, False, None
    skip = _in_pragma(toks)
    # a frame per open "{": [class body, open ( and [, in an initialiser, open template brackets,
    #                        the statement declares no field, at the start of a statement]
    for i, t in enumerate(toks):
        k, x = t.kind, t.text
        f = frames[-1] if frames else None
        if k == DIRECTIVE:
            if directive_name(t) in _RENAMED_IN:
                p, inside = '', _in_pragma(t.sub) if any(s.text in _PRAGMA_WORDS for s in t.sub) else ()
                for s in t.sub[2:]:
                    if s.kind == IDENT and id(s) not in inside:
                        out.append((s, 'member' if p in ('.', '->') else 'other', t, False))
                    p = s.text
        elif k == IDENT:
            if id(t) in skip:
                pass                                    # a word of a pragma: never renamed
            elif prev is not None and prev.kind == PUNCT and prev.text in ('.', '->'):
                out.append((t, 'member', None, False))
            elif (f and f[0] and not (f[1] or f[2] or f[3] or f[4]) and x not in KEYWORDS and i + 1 < len(toks)
                  and toks[i + 1].kind == PUNCT and toks[i + 1].text in (';', ',', '=', '{', '[', ':')
                  and (prev.text in ('>', '>>', '*', '&', '&&', ',', '}') if prev.kind == PUNCT else prev.kind == IDENT and (
                      prev.text not in KEYWORDS or prev.text in _BUILTIN or prev.text in ('const', 'volatile', 'auto')))):
                out.append((t, 'decl', None, False))
            else:
                out.append((t, 'other', None, inclass > 0 or (prev is not None and prev.kind == PUNCT and prev.text == '::')))
            if f:
                if f[5] and x in _NO_FIELD:
                    f[4] = True
                f[5] = False
        elif k == PUNCT and x == '{':
            if f:
                f[5] = False
            frames.append([_class_open(toks, i), 0, False, 0, False, True])
            inclass += frames[-1][0]
        elif k == PUNCT and x == '}':
            if frames:
                inclass -= frames.pop()[0]
                if frames and not frames[-1][1] and not frames[-1][2]:
                    frames[-1][4], frames[-1][5] = False, True      # a body ended: the next statement starts
            else:
                unbalanced = True
        elif f:
            if k == PUNCT and x in ('(', '['):
                f[1] += 1
            elif k == PUNCT and x in (')', ']'):
                f[1] = max(0, f[1] - 1)
            elif k == PUNCT and not f[1]:
                if x == ';':
                    f[2], f[3], f[4] = False, 0, False
                elif x == ',' and not f[3]:
                    f[2] = False
                elif x == '=' and not f[3]:
                    f[2] = True
                elif x == '<' and not f[2] and prev is not None and prev.kind == IDENT and (
                        prev.text not in KEYWORDS or prev.text == 'template'):
                    f[3] += 1
                elif x in ('>', '>>') and f[3]:
                    f[3] = max(0, f[3] - len(x))
            f[5] = k == PUNCT and (x == ';' or (x == ':' and prev is not None and prev.text in ('public', 'private', 'protected')))
        prev = t
    return out, unbalanced or bool(frames)


def check_map(rules, sources, allow_existing):
    """-> (lookup {(name, context): Rule}, list of reasons to refuse the map)."""
    errors, lookup, target = [], {}, {}
    for r in rules:
        for name in (r.old, r.new):
            if not _IDENT.fullmatch(name) or name in KEYWORDS:
                errors.append('line %d: %r is not an identifier that can be renamed' % (r.line, name))
        if r.old == r.new:
            errors.append('line %d: %s renames a name to itself' % (r.line, r.old))
        twice = {lookup[r.old, c].line for c in r.ctxs if (r.old, c) in lookup}
        for line in sorted(twice):
            errors.append('lines %d and %d: two rules for %s in the same context' % (line, r.line, r.old))
        for c in r.ctxs:
            lookup.setdefault((r.old, c), r)
        other = target.setdefault(r.new, r)             # in any context: a field is declared in one and used in another
        if other.old != r.old:
            errors.append('lines %d and %d: %s and %s would both become %s'
                          % (other.line, r.line, other.old, r.old, r.new))
    wanted = {r.new for r in rules} - allow_existing
    seen, fields = defaultdict(list), {}
    for src in sources:
        for t, ctx, _, _ in src.occ[0]:
            if t.text in wanted and (t.text, ctx) not in lookup:
                seen[t.text].append('%s:%d' % (t.file, t.line))
            if ctx == 'decl':
                fields.setdefault(t.text, t)
    for name, places in sorted(seen.items()):
        by = ', '.join(sorted({r.old for r in rules if r.new == name}))
        errors.append('%s is the new name of %s but already occurs %s (%s%s). If that is the same '
                      'entity or cannot be confused, accept with --allow-existing %s' % (
                          name, by, _plural(len(places), 'time'), ', '.join(places[:5]),
                          ', ...' * (len(places) > 5), name))
    for name in sorted({r.old for r in rules} & fields.keys()):     # a field: declaration and uses go together
        use, decl = (lookup[name, c].new if (name, c) in lookup else name for c in ('member', 'decl'))
        if use != decl:
            errors.append('%s is a field (declared at %s): the map would make its declaration %s and its uses after '
                          '"." and "->" %s. Write "field %s NEW" for the field and "nonfield %s NEW" for every other %s'
                          % (name, _where(fields[name]), decl, use, name, name, name))
    return lookup, errors


def keys(src, comments, lookup=None):
    """(tokens, comparison keys) of a file, with or without comments, after the renames of lookup."""
    toks = src.tokens if comments else src.code
    if not lookup:
        return toks, [key(t) for t in toks]
    new, subs = {}, defaultdict(dict)
    for t, ctx, parent, _ in src.occ[0]:
        r = lookup.get((t.text, ctx))
        if r:
            (new if parent is None else subs[id(parent)])[id(t)] = r.new
    out = []
    for t in toks:
        if id(t) in new:
            out.append((IDENT, new[id(t)]))
        elif id(t) in subs:
            tx = [subs[id(t)].get(id(s), s.text) for s in t.sub]
            out.append((DIRECTIVE, directive_text(t.sub, tx), tuple(tx)))
        else:
            out.append(key(t))
    return toks, out


def compare_file(rep, o, n, ignore, regexes, lookup, limit):
    ot, ok = keys(o, not ignore, lookup)
    nt, nk = keys(n, not ignore)
    if ok != nk:
        rep.diff('DIFFERENT %s' % o.rel + ('' if o.rel == n.rel else ' / ' + n.rel))
        show_diff(ot, ok, nt, nk, limit)
    if ignore:
        comment_diff(rep, o.comments, n.comments, True, regexes, '')


def compare_trees(rep, old, new, a, lookup=None):
    regexes = [re.compile(r) for r in a.removed_comments_match or ()]
    for k in sorted(old.keys() | new.keys()):
        if k not in old or k not in new:
            rep.diff('ONLY IN %s: %s' % ('OLD' if k in old else 'NEW', k))
        else:
            compare_file(rep, old[k], new[k], a.ignore_comments, regexes, lookup, a.max_diffs)
    other_files(rep, old, new)


def cmd_same(a):
    rep = Report()
    old, new = load_pair(a.old, a.new)
    preflight(rep, old, new, _names(a.allow_hazard))
    compare_trees(rep, old, new, a)
    return rep.finish('same: %s, comments %s' % (
        _plural(len(old), 'file'), 'not compared' if a.ignore_comments else 'compared'))


def _refused(errors):
    for e in errors:
        print('MAP REFUSED: ' + e)
    print('TOKDIFF: DIFFERENT (the map is refused: %s)' % _plural(len(errors), 'reason'))
    return 1


def cmd_rename_check(a):
    rules = parse_map(a.map)
    old, new = load_pair(a.old, a.new)
    lookup, errors = check_map(rules, old.values(), _names(a.allow_existing))
    if errors:
        return _refused(errors)
    rep = Report()
    preflight(rep, old, new, _names(a.allow_hazard), (rules, lookup))
    compare_trees(rep, old, new, a, lookup)
    for src in old.values():
        for t, ctx, _, _ in src.occ[0]:
            if (t.text, ctx) in lookup:
                lookup[t.text, ctx].count += 1
    for r in rules:
        print('%6d  %s' % (r.count, r))
    return rep.finish('rename-check: %s, %s' % (
        _plural(len(old), 'file'), _plural(sum(r.count for r in rules), 'renamed token')))


def _write_all(todo):
    """todo: (path, new bytes, old bytes). Writes every file or none: temporary files next to the targets
    first, then one replace each; if a replace fails, the files already replaced get their old bytes back."""
    tmps, done = [], []
    try:
        for p, data, _ in todo:
            if not os.access(p, os.W_OK):
                raise OSError('%s is not writable' % p)
        for p, data, _ in todo:
            tmps.append(p + '.tokdiff-tmp')
            with open(tmps[-1], 'wb') as f:
                f.write(data)
            shutil.copymode(p, tmps[-1])
        for (p, _, before), tmp in zip(todo, tmps):
            os.replace(tmp, p)
            done.append((p, before))
    except OSError as e:
        lost = []
        for p, before in done:
            try:
                with open(p, 'wb') as f:
                    f.write(before)
            except OSError:
                lost.append(p)
        for tmp in tmps:
            if os.path.exists(tmp):
                try:
                    os.remove(tmp)
                except OSError:
                    pass
        raise Usage('cannot write (%s); %s' % (e, 'RENAMED AND NOT RESTORED: ' + ', '.join(lost) if lost
                                               else 'no file was changed'))


def cmd_rename(a):
    rules = parse_map(a.map)
    old, ids = Files(), set()
    for p in a.paths:
        got = load(p)
        for src in got.values():
            # one file is renamed once, however often and in whatever spelling it is named (a.cpp and A.CPP on a
            # file system without case), and it is written under the name it has on the disk
            real = os.path.realpath(src.path)
            st = os.stat(real)
            ident = (st.st_dev, st.st_ino) if st.st_ino else os.path.normcase(real)
            if ident not in ids:
                ids.add(ident)
                src.path = real
                old[real] = src
        old.other.update(got.other)
    if not old:
        raise Usage('no C/C++ file to rename in (extensions: %s)' % ' '.join(sorted(SOURCE_EXT)))
    lookup, errors = check_map(rules, old.values(), _names(a.allow_existing))
    if errors:
        return _refused(errors)
    rep = Report()
    new, todo = Files(), []
    for p in sorted(old):                               # the result in memory: checked like rename-check checks it
        src = old[p]
        edits = sorted((t.start, t.end, lookup[t.text, c]) for t, c, _, _ in src.occ[0] if (t.text, c) in lookup)
        new[p] = src
        if edits:
            parts, last = [], 0
            for start, end, r in edits:
                parts += [src.data[last:start], r.new.encode('latin-1')]
                last = end
                r.count += 1
            data = b''.join(parts + [src.data[last:]])
            new[p] = Source(src.key, src.rel, src.path, data)
            todo.append((p, data, src.data, len(edits)))
    preflight(rep, old, new, _names(a.allow_hazard), (rules, lookup))
    for p, _, _, _ in todo:
        if keys(new[p], True)[1] != keys(old[p], True, lookup)[1]:
            rep.diff('NOT RENAMED %s: the result would not lex as the renamed tokens' % old[p].rel)
    for r in rules:
        print('%6d  %s' % (r.count, r))
    if old.other:
        print('not looked at (no C/C++ extension): %s' % _plural(len(old.other), 'file'))
    if not rep.diffs:
        _write_all([x[:3] for x in todo])
        for p, _, _, count in todo:
            print('%6d  in %s' % (count, p))
    return rep.finish('rename: %s in %s %s' % (
        _plural(sum(r.count for r in rules), 'token'), _plural(len(todo), 'file'),
        'not written' if rep.diffs else 'renamed, every other byte kept'))


# -------------------------------------------------------------------------------------- moves, functions

_UNITS = {'.c', '.cc', '.cpp', '.cxx'}                  # a file with such an extension is a translation unit
_LINKED = ('function', 'prototype', 'variable', 'extern_decl', 'declaration')
_AFTER, _BEFORE, _APART = 1, 2, 4                       # where a chunk stands as seen from another one
_OP_ALSO = {'==': ('!=',), '<=>': ('<', '>', '<=', '>='), '()': ('(',), '[]': ('[',), 'new[]': ('new',),
            'delete[]': ('delete',)}


# The headers of the standard library: "each may be included more than once, with no effect different from being
# included exactly once", except <cassert> / <assert.h>, which read NDEBUG every time.
_STD_HEADERS = {'<%s>' % h for h in '''
    algorithm any array atomic barrier bit bitset charconv chrono codecvt compare complex concepts condition_variable
    coroutine deque exception execution expected filesystem flat_map flat_set format forward_list fstream functional
    future generator initializer_list iomanip ios iosfwd iostream istream iterator latch limits list locale map mdspan
    memory memory_resource mutex new numbers numeric optional ostream print queue random ranges ratio regex
    scoped_allocator semaphore set shared_mutex source_location span spanstream sstream stack stacktrace stdexcept
    stdfloat stop_token streambuf string string_view strstream syncstream system_error thread tuple type_traits
    typeindex typeinfo unordered_map unordered_set utility valarray variant vector version
    cctype cerrno cfenv cfloat cinttypes climits clocale cmath csetjmp csignal cstdarg cstddef cstdint cstdio cstdlib
    cstring ctime cuchar cwchar cwctype ctype.h errno.h fenv.h float.h inttypes.h limits.h locale.h math.h setjmp.h
    signal.h stdarg.h stddef.h stdint.h stdio.h stdlib.h string.h time.h uchar.h wchar.h wctype.h'''.split()}


class Problem:
    def __init__(self, rule, names, label, text):
        self.rule, self.names, self.label, self.text = rule, set(names), label, text


def _desc(c):
    return '%s %s (%s)' % (c.kind, _show(c.name, 40) or _show(_join(c.tokens[:6]), 40), _where(c.tokens[0]))


def _rel(c, x, unit):
    """Where x stands as seen from c in a translation unit that holds x (bits): _AFTER: x comes after c, so c
    is visible to x; _BEFORE: x comes before c; _APART: the unit does not hold c. "After" goes through
    #include: a chunk of a .cpp file comes after the chunks of the headers it includes above it."""
    w = c.where.get(unit)
    if w is None:
        return _APART
    lo, hi = x.where[unit]
    return (_AFTER if w[0] < hi else 0) | (_BEFORE if w[1] > lo else 0)


def _say(m):
    return ' and '.join(text for bit, text in ((_AFTER, 'after it'), (_BEFORE, 'before it'), (_APART, 'in another file'))
                        if m & bit) or 'nowhere'


def _startup(v):
    """(the names --allow takes, the label, what it is) of a chunk with start-up code."""
    if v.order == 2:
        return set(v.names) | {v.type_name}, v.type_name, 'class type %s' % v.type_name
    return set(v.names) | {v.name}, v.name, ('a prototype, or a variable with a non-literal initialiser' if v.kind == 'declaration'
                                             else 'non-literal initialiser')


def _all_chunks(rep, side, label):
    out = []
    for k in sorted(side):
        for c in side[k].chunks:
            if c.kind == 'unclassified':
                rep.diff('CANNOT CLASSIFY %s %s:%d: %s' % (label, c.file, c.line, c.note))
            out.append(c)
    return out


def _flat(chunks):
    """The chunks and, behind each conditional block, the chunks of its branches (recursively)."""
    for c in chunks:
        yield c, True
        stack = list(c.inner)
        while stack:
            d = stack.pop(0)
            yield d, False
            stack = list(d.inner) + stack


def _signatures(c):
    """What tells two declarations of one name apart. Declarations of the same entity have the same
    signature: a prototype and its definition (default arguments left out), "extern int x;" and "int x;". A
    parameter list with default arguments is a second signature of its own: two prototypes can give the same
    function other defaults. A "declaration" (prototype or variable, the chunker cannot tell) has the
    signature of the prototype it may be. A forward declaration of a type has one that is not the one of
    the definition: with only the former visible the type is incomplete."""
    k = c.kind
    if k in ('function', 'prototype', 'declaration') and c.params:      # "int area(Shape *s);" may be a prototype
        out, depth, skip, full = [], 0, False, [t.text for t in c.tokens[c.params[0]:c.params[1]]]
        for t in c.tokens[c.params[0]:c.params[1]]:
            if t.kind == PUNCT:
                depth += (t.text in _OPEN) - (t.text in _CLOSERS)
                if depth == 1 and t.text == '=':
                    skip = True
                elif (depth == 1 and t.text == ',') or depth == 0:
                    skip = False
            if not skip:
                out.append(t.text)
        sig = 'function', c.path, c.name.rpartition('::')[0], tuple(out)
        return [sig] if out == full else [sig, ('defaults', c.path, tuple(full))]
    if k in _LINKED:
        return [('variable', c.path)]
    if k in ('type', 'typedef', 'using', 'namespace_alias'):
        return [(k if k == 'type' else 'alias', c.path, c.ident[1])]
    if k == 'type_decl':
        return [('type_decl', c.path)]
    return []


class Tree:
    """One side of "moves": the top-level chunks of every file, the macros, the include graph and the
    translation units (Chunk.where: {unit: [first, last place of the chunk in it]})."""

    def __init__(self, rep, files, label):
        self.files, self.label = files, label
        self.chunks = _all_chunks(rep, files, label)
        self.macros = defaultdict(set)                  # macro -> the identifiers of its bodies
        self.params = set()                             # the parameter names of all macros
        for toks in [c.tokens for c in self.chunks] + [src.code for src in included_others(files).values()]:
            for t in toks:                              # (an included file without a C/C++ extension: its macros count)
                if t.kind == DIRECTIVE and directive_name(t) == 'define' and len(t.sub) > 2:
                    self.macros[t.sub[2].text] |= {s.text for s in t.sub[3:] if s.kind == IDENT}
                    self.params |= _macro_params(t)
        self._reach = {}
        self.guards = {k: next(c.name for c in src.chunks if c.kind == 'guard') for k, src in files.items()
                       if any(c.kind == 'guard' for c in src.chunks)}
        self.once = {k for k, src in files.items() if any(c.kind in ('guard', 'pragma_once') for c in src.chunks)}
        self.again = set()                              # files that a unit reaches more than once
        self.outside = {}       # unit -> (places, the chunks there, their header names) of its #includes of files that are not read
        self._before = {}
        self.embedded = {}      # file -> where: included inside a block (or by such a file), so not at file scope
        self.computed = {}      # id -> [directive, inside a block]: "#include MACRO", nobody knows which file
        self.order = {}         # unit -> its chunks in the order of the expansion
        self.repeat = {}        # unit -> the files without guard that it expands more than once
        self.roots = []                                 # the files a translation unit starts at
        self._units(rep)
        # the units that are compiled; in a tree without a .cpp file every root counts as one
        self.real = {r for r in self.roots if os.path.splitext(r)[1].lower() in _UNITS} or set(self.roots)
        self._linkage()

    def units(self, c):
        """The translation units that compile the chunk."""
        return self.real.intersection(c.where)

    def reach(self, name):
        """Every identifier a use of the macro can stand for: its bodies and those of the macros in them."""
        got = self._reach.get(name)
        if got is None:
            got, todo = set(), [name]
            while todo:
                for n in self.macros.get(todo.pop(), ()):
                    if n not in got:
                        got.add(n)
                        todo.append(n)
            self._reach[name] = got
        return got

    def mentions(self, c):
        """(every identifier the chunk mentions, also through the macros it uses; those only reached through a macro)."""
        every = c.ids()[0]
        via = set()
        for m in every & self.macros.keys():
            via |= self.reach(m)
        return every | via, via - every

    @staticmethod
    def _resolve(low, k, header):
        """The file among low ({lower-case path: path}) that an #include in file k names, or None."""
        name = posixpath.normpath(_fs(header[1:-1]).replace('\\', '/').strip(_BLANKS))
        for cand in (posixpath.normpath(posixpath.join(posixpath.dirname(k), name)), name):
            if cand.lower() in low:
                return low[cand.lower()]
        hits = [f for lower, f in low.items() if lower.endswith('/' + name.lower())]
        return hits[0] if len(hits) == 1 else None

    def _units(self, rep):
        files = self.files
        low = {k.lower(): k for k in files}
        low_other = {k.lower(): k for k in files.other}
        inc = {}            # file -> per chunk: (the files of the tree it includes, the names of those that are not read)
        for k, src in files.items():
            inc[k] = []
            for c in src.chunks:
                dirs = [t for t in c.tokens if t.kind == DIRECTIVE and directive_name(t) in _INCLUDES]
                heads = [h.text for h in _header_names(dirs)]
                for t in dirs:
                    if not any(h.kind == HEADER for h in t.sub):
                        self.computed[id(t)] = [t, False]
                got, rest = [], []
                for h in heads:
                    g = self._resolve(low, k, h)
                    if g and g != k:
                        got.append(g)
                    else:
                        rest.append(h)
                        if c.kind == 'include' and self._resolve(low_other, k, h):
                            # a file of the tree that is not lexed (table.inc): nobody knows what it holds, so
                            # its #include is an ordinary chunk that must match and keep what follows it
                            c.kind, c.name, c.names = 'directive', c.tokens[0].text, []
                inc[k].append((got, tuple(rest)))
                if c.kind == 'include' and got:
                    c.target = got[0]
        # #includes that do not stand at file scope: inside a namespace or extern "C" block, a function body, a
        # class. What such a file holds is not what its chunks look like (statements, members of the namespace);
        # the files it includes go the same way. Chunk.embeds: what the #includes inside a chunk resolve to.
        todo = []
        for k, src in files.items():
            for c, _ in _flat(src.chunks):
                if c.kind == 'include' and all(e[:1] == '#' for e in c.path):
                    continue                            # at file scope (also inside a conditional block)
                dirs = [t for t in c.tokens if t.kind == DIRECTIVE and directive_name(t) in _INCLUDES]
                if not dirs:
                    continue
                c.embeds = tuple(self._resolve(low, k, h.text) or self._resolve(low_other, k, h.text) or h.text
                                 for h in _header_names(dirs))
                if c.kind == 'conditional':
                    continue                            # its branches are chunks of their own
                for t in dirs:
                    if id(t) in self.computed:
                        self.computed[id(t)][1] = True
                    for h in _header_names([t]):
                        g = self._resolve(low, k, h.text)
                        if g and g not in self.embedded:
                            self.embedded[g] = _where(t)
                            todo.append(g)
        for k, src in included_others(files).items():   # nobody knows where such a file is included, nor what it holds
            for h in _header_names(src.code):
                g = self._resolve(low, k, h.text)
                if g and g not in self.embedded:
                    self.embedded[g] = _where(h)
                    todo.append(g)
        while todo:
            k = todo.pop()
            for h in _header_names(files[k].code):
                g = self._resolve(low, k, h.text)
                if g and g not in self.embedded:
                    self.embedded[g] = self.embedded[k]
                    todo.append(g)
        included = {g for lists in inc.values() for got, _ in lists for g in got}
        budget = 20 * len(self.chunks) + 1000

        def unit(root):
            place, seen, opened, order, again = [0], set(), [], [], set()
            self.roots.append(root)

            def walk(k):
                if k in opened or len(opened) > 200:
                    if k not in self.once:
                        again.add(k)                    # it includes itself: cut here, the compiler goes on
                    return
                if k in seen:
                    self.again.add(k)
                    if k in self.once:
                        return
                    again.add(k)
                seen.add(k)
                opened.append(k)
                for c, (got, rest) in zip(files[k].chunks, inc[k]):
                    if place[0] > budget:
                        break
                    w = c.where.setdefault(root, [place[0], place[0]])
                    w[1] = place[0]
                    order.append(c)
                    if rest:
                        places, holders, names = self.outside.setdefault(root, ([], [], []))
                        places.append(place[0])
                        holders.append(c)
                        names.append(rest)
                    place[0] += 1
                    for g in got:
                        walk(g)
                opened.pop()
            walk(root)
            self.order[root] = order
            if again:
                self.repeat[root] = sorted(again)
            if place[0] > budget:
                rep.diff('CANNOT JUDGE %s %s: its #includes without guards expand to more than %d chunks'
                         % (self.label, root, budget))
        for k in sorted(files):
            if k not in included or os.path.splitext(k)[1].lower() in _UNITS:
                unit(k)
        for k in sorted(files):                         # headers that only include each other
            if any(not c.where for c in files[k].chunks):
                unit(k)

    def _linkage(self):
        """Internal linkage and names that the tokens of a declaration do not show. A macro of the tree in its
        head may hide "static", and it may hold the declared names: its arguments ("COUNTER(hits);" with
        "#define COUNTER(name) static int name") and, where the macro is the whole declarator
        ("DECLARE_COUNTER;"), the identifiers of its body. A name declared static before (static int f(); ...
        int f() { }) stays internal. The chunks inside a conditional block are looked at too, for
        "functions"; they stand where their block stands."""
        macros, by, top = self.macros.keys(), defaultdict(list), None
        types = self._types()
        for c, is_top in _flat(self.chunks):
            if is_top:
                top = c
            else:
                c.where = top.where
            if c.params and c.kind in ('prototype', 'declaration'):
                self._retype(c, types)
            if c.kind in _LINKED and not macros.isdisjoint(c.head):
                c.internal = True
                toks, j = c.tokens, 0
                while j < len(toks) - 1 and (c.body is None or j < c.body[0]):
                    if toks[j].kind == IDENT and toks[j].text in macros and toks[j].text in c.head and toks[j + 1].text == '(':
                        try:
                            end = _close(toks, j + 1, len(toks))
                        except ChunkError:
                            break
                        c.names = c.names + [t.text for t in toks[j + 2:end]
                                             if t.kind == IDENT and t.text not in KEYWORDS and t.text not in c.names]
                        j = end
                    j += 1
                if c.name in macros:
                    c.names = c.names + sorted(n for n in self.reach(c.name)
                                               if n not in KEYWORDS and n not in self.params and n not in c.names)
            for n in c.names:
                by[n].append(c)
        for n, cs in by.items():
            first = [c for c in cs if c.internal]
            if first and len(first) < len(cs):
                for c in cs:        # "<=": two chunks of one conditional block stand at the same place
                    if not c.internal and c.kind in _LINKED and any(
                            s.where[u][0] <= w[1] for s in first for u, w in c.where.items() if u in s.where):
                        c.internal = True

    def _types(self):
        """The names that the tree declares as types and as nothing else (no variable, function, enumerator,
        macro or namespace of that name anywhere in it). None where that cannot be known: a chunk is
        unclassified, a file is included inside a block, or an included file is not read."""
        if self.embedded or included_others(self.files) or any(c.kind == 'unclassified' for c, _ in _flat(self.chunks)):
            return set()
        types, others = set(), set(self.macros) | self.params
        for c, _ in _flat(self.chunks):
            if c.kind in ('type', 'type_decl', 'typedef') or (c.kind == 'using' and any(t.text == '=' for t in c.tokens)):
                types.add(c.name)
                others.update(n for n in c.names if n != c.name)        # enumerators
            else:
                others.update(c.names)
        return types - others - KEYWORDS - {''}

    def _retype(self, c, types):
        """Prototype or variable, with what the tree knows. A prototype with a macro of the tree among its
        arguments can be a variable (the macro can be an operator: "Foo x(a TIMES b);"), and so can one with a
        macro in its head whose arguments prove nothing ("void PTR p(g());"). A "declaration" (the chunker could
        not tell) is a prototype where an argument starts with a type of the tree: "int area(Shape *s);",
        "int f(bbRef<Rooms> r);"."""
        macros = self.macros.keys()
        args = c.tokens[c.params[0] + 1:c.params[1] - 1]
        in_head = not macros.isdisjoint(c.head)
        in_args = not macros.isdisjoint(t.text for t in c.tokens[c.params[0]:] if t.kind == IDENT)
        if c.kind == 'prototype':
            void = 'void' in c.head and not in_head and all(t.text != '*' for t in c.tokens[:c.params[0]])
            if not void and (in_args or (in_head and args and _params(args) != (True, False))):
                c.kind, c.order = 'declaration', 1
        elif (types and not in_head and not in_args and not c.scoped and '::' not in c.name
              and c.params[1] == len(c.tokens) - 1 and sum(t.kind == IDENT for t in c.tokens[:c.params[0]]) > 1
              and _params(args, types) == (True, False)):
            c.kind, c.order, c.const, c.names = 'prototype', 0, False, [c.name]
            c.internal = 'static' in c.head or any('<anon>' in e for e in c.path)

    def feeds(self, c, x, unit):
        """True if in the translation unit a file that is not read is included after c and before x: what that
        header gives x can depend on c (#define NOMINMAX before windows.h)."""
        w = c.where.get(unit)
        if w is None:
            return False
        places = self.outside.get(unit, ((),))[0]
        i = bisect.bisect_right(places, w[0])
        return i < len(places) and places[i] < x.where[unit][1]

    def before(self, unit, place):
        """(how many chunks with such an #include, {name: how often}) of the files that are not read (headers
        outside the tree, files of the tree without a C/C++ extension) and that the translation unit includes
        before the place. The chunks themselves are the first that many of self.outside[unit][1]."""
        places, _, names = self.outside.get(unit, ((), (), ()))
        i = bisect.bisect_left(places, place)
        got = self._before.get((unit, i))
        if got is None:
            got = self._before[unit, i] = Counter(h for hs in names[:i] for h in hs)
        return i, got

    def guard_problems(self):
        out, by = [], defaultdict(list)
        for k, name in self.guards.items():
            by[name].append(k)
        for name, ks in sorted(by.items()):
            if len(ks) > 1:
                out.append(Problem('guard', [name], name, '%s is the include guard of %s in %s: a translation unit '
                                   'reads only the first of them' % (name, ' and '.join(sorted(ks)), self.label)))
            users = [c for c in self.chunks if c.kind != 'guard' and name in self.mentions(c)[0]]
            if users:
                out.append(Problem('guard', [name], name, '%s is the include guard of %s in %s, and %s mentions it too%s: '
                                   'it is more than a guard' % (name, ks[0], self.label, _desc(users[0]),
                                                                ' (and %d more)' % (len(users) - 1) if users[1:] else '')))
        return out

    def signatures(self):
        """{name: {signature: [chunks]}} of everything the top-level chunks declare."""
        out = defaultdict(lambda: defaultdict(list))
        for c in self.chunks:
            for sig in _signatures(c):
                for n in c.names:
                    out[n][sig].append(c)
        return out


def _embedded_changed(to, tn, old, new):
    """[(file, where it is included)]: the files that are included inside a block on one side at least and
    whose tokens are not the same on both sides."""
    return [(k, to.embedded.get(k) or tn.embedded[k]) for k in sorted(to.embedded.keys() | tn.embedded.keys())
            if k not in old or k not in new or [key(t) for t in old[k].code] != [key(t) for t in new[k].code]]


def _differ(old, new):
    return old.keys() != new.keys() or any(old[k].data != new[k].data for k in old)


def _op_tokens(name):
    """The token texts that are a use of the operator function "operator<": {'<'}."""
    sym = name[len('operator'):].strip()
    if sym.startswith('""'):
        return None                                     # a literal operator: used by a suffix
    return {sym, *_OP_ALSO.get(sym, ())}


def cmd_moves(a):
    rep = Report()
    old, new = load_pair(a.old, a.new)
    allow = _names(a.allow)
    preflight(rep, old, new, _names(a.allow_hazard), moves=True)
    other_files(rep, old, new)
    to, tn = Tree(rep, old, 'OLD'), Tree(rep, new, 'NEW')
    oc, nc = to.chunks, tn.chunks
    for tree in (to, tn) if _differ(old, new) else ():
        for t, _ in tree.computed.values():
            rep.diff('CANNOT JUDGE %s %s: %s has no header name, so the tool cannot tell which file it includes and what '
                     'the chunks behind it see' % (tree.label, _where(t), _show(t.text)))
    problems = to.guard_problems() + tn.guard_problems()
    for k in sorted(old.keys() | new.keys()):
        for name, label in ((to.guards.get(k), 'OLD'), (tn.guards.get(k), 'NEW')):
            if name and to.guards.get(k) != tn.guards.get(k):
                problems.append(Problem('guard', [name], name, '%s is the include guard of %s in %s only: if the compiler '
                                        'options or a header outside the tree define %s, the compiler skips the file '
                                        'there, and the tool cannot see that' % (name, k, label, name)))
        if (k in to.once) != (k in tn.once) and (k in to.again or k in tn.again):
            problems.append(Problem('guard', [k], k, '%s has an include guard or "#pragma once" in %s only, and a '
                                    'translation unit includes it more than once'
                                    % (k, 'OLD' if k in to.once else 'NEW')))

    listed = 0                                          # includes, "#pragma once" and include guards per file
    for k in sorted(old.keys() | new.keys()):
        lo, ln = ([c.tokens[0].text for c in side[k].chunks if c.kind in EXEMPT and not c.path] if k in side else None
                  for side in (old, new))
        if lo != ln:
            print('includes and guards of %s:\n  OLD: %s\n  NEW: %s' % (k, *(
                'no such file' if x is None else '; '.join(x) or 'none' for x in (lo, ln))))
        else:
            listed += 1
    print('includes and guards: %s unchanged' % _plural(listed, 'file'))

    def exempt(c):                                      # an #include inside a namespace or extern "C" must match
        return c.kind in EXEMPT and not c.path

    groups = defaultdict(lambda: ([], []))              # pairing: equal chunks, same file first
    for k, chunks in enumerate((oc, nc)):
        for c in chunks:
            if not exempt(c):
                groups[c.ident][k].append(c)
    pairs, only_old, only_new = [], [], []
    went = defaultdict(Counter)                         # old file -> where its one-of-a-kind chunks went
    for olds, news in groups.values():
        if len(olds) == len(news) == 1:
            pairs.append((olds[0], news[0]))
            went[olds[0].file][news[0].file] += 1
    for olds, news in groups.values():                  # duplicates: same file first, then with their neighbours
        if len(olds) == len(news) == 1:
            continue
        news = list(news)
        for c in olds:
            if news:
                d = max(news, key=lambda d: (d.file == c.file, went[c.file][d.file]))
                news.remove(d)
                pairs.append((c, d))
            else:
                only_old.append(c)
        only_new += news

    # scope: the same tokens inside a namespace or a conditional block on one side only
    seen = defaultdict(list)
    for c, top in _flat(only_old):
        seen[c.ident[1]].append((c, top))
    for d, dtop in list(_flat(only_new)):
        for c, top in seen.get(d.ident[1], ()):
            if c.path != d.path and (top or dtop) and c.mate is None and d.mate is None:
                what = ' / '.join(c.path) or 'no block', ' / '.join(d.path) or 'no block'
                p = Problem('scope', c.names if top and dtop else (), c.name,
                            '%s is inside [%s] in OLD and inside [%s] in NEW (%s:%d)' % (_desc(c), *what, d.file, d.line))
                problems.append(p)
                if top and dtop:
                    if _allowed(p, allow):
                        pairs.append((c, d))
                    c.mate = d.mate = True              # not also "only in"
                break
    only_old = [c for c in only_old if c.mate is None]
    only_new = [c for c in only_new if c.mate is None]
    for c, d in pairs:
        c.mate, d.mate = d, c
    pairs = [(c, d) for c, d in pairs if c.mate is d]
    moved = Counter((c.file, d.file) for c, d in pairs if c.file != d.file)
    stay = len(pairs) - sum(moved.values())

    # what is left: a chunk with the same kind, name and path on both sides has changed
    by_name = defaultdict(lambda: ([], []))
    for k, chunks in enumerate((only_old, only_new)):
        for c in chunks:
            by_name[c.kind, c.name, c.path][k].append(c)
    for (kind, name, path), (olds, news) in by_name.items():
        if name and len(olds) == 1 and len(news) == 1:
            c, d = olds[0], news[0]
            rep.diff('CHANGED %s / NEW %s:%d' % (_desc(c), d.file, d.line))
            show_diff(c.tokens, list(c.ident[1]), d.tokens, list(d.ident[1]), 3)
        else:
            for label, chunks in (('OLD', olds), ('NEW', news)):
                for c in chunks:
                    rep.diff('ONLY IN %s %s: %s' % (label, _desc(c), _show(_join(c.tokens[:12]), 90)))

    # #include of a header outside the tree: need not match, but its place against directives must not change.
    # (One of the tree is not looked at: the chunks of its file stand where it is included.)
    for k in sorted(old.keys() | new.keys()):
        lists = [defaultdict(list), defaultdict(list)]
        for n, side in enumerate((old, new)):
            for c in side[k].chunks if k in side else ():
                if c.kind == 'include' and not c.path and c.target is None:
                    lists[n][c.tokens[0].text].append(c)
        for text in sorted(lists[0].keys() | lists[1].keys()):
            olds, news = lists[0][text], lists[1][text]
            for c, d in zip(olds, news):
                c.mate, d.mate = d, c
                pairs.append((c, d))
            for label, c, tree in [('OLD', c, to) for c in olds[len(news):]] + [('NEW', c, tn) for c in news[len(olds):]]:
                before = [b for b in tree.files[k].chunks[:c.index] if not exempt(b)]
                if before:
                    problems.append(Problem('include', [c.name], c.name, '%s in %s stands after %s and has no '
                                            'counterpart in %s' % (_desc(c), label, _desc(before[-1]),
                                                                   'NEW' if label == 'OLD' else 'OLD')))

    for c, d in pairs:                                  # linkage found on one side counts for both
        c.internal = d.internal = c.internal or d.internal

    # #includes inside a block: the file must be the same on both sides, and the same file must be meant
    for k, where in _embedded_changed(to, tn, old, new):
        problems.append(Problem('include', [k], k, '%s is included inside a block (%s) or by a file that is: what it holds '
                                'does not stand at file scope, so its chunks are not what they look like (statements of a '
                                'function, members of a namespace). The tool can only take such a file as a whole, and it is '
                                'not the same in OLD and NEW' % (k, where)))
    for c, d in pairs:
        if c.embeds != d.embeds:
            h = next(x for x, y in zip(c.embeds, d.embeds) if x != y)
            problems.append(Problem('include', [h], h, '%s holds an #include that named %s in OLD and names %s in NEW (%s:%d)'
                                    % (_desc(c), h, next(y for x, y in zip(c.embeds, d.embeds) if x != y), d.file, d.line)))

    # repeat: a file without guard that a translation unit expands more than once. Its chunks stand at several
    # places there, and the rules below know the first and the last one only (what stands between them looks
    # the same from every side). So such a unit must expand to the same chunks in the same order.
    def listed(c):
        return c.kind in ('pragma_once', 'guard') or (c.kind == 'include' and not c.path and c.target is not None)
    for u in sorted(to.repeat.keys() | tn.repeat.keys()):
        names = sorted(set(to.repeat.get(u, ())) | set(tn.repeat.get(u, ())))
        eo, en = ([c for c in tree.order[u] if not listed(c)] if u in tree.order else None for tree in (to, tn))
        if eo is None or en is None:
            problems.append(Problem('repeat', names, names[0], 'the translation unit %s includes %s more than once (no include '
                                    'guard), and there is no translation unit of that name on the other side to compare it with'
                                    % (u, ', '.join(names))))
        elif [c.ident for c in eo] != [c.ident for c in en]:
            i = next((i for i, (c, d) in enumerate(zip(eo, en)) if c.ident != d.ident), min(len(eo), len(en)))
            problems.append(Problem('repeat', names, names[0], 'the translation unit %s includes %s more than once (no include '
                                    'guard): a chunk of such a file stands at several places, which the tool cannot follow, so '
                                    'the unit must expand to the same chunks in the same order on both sides, and it does not: '
                                    'chunk %d is %s in OLD and %s in NEW' % (
                                        u, ', '.join(names), i + 1, *('"%s" (%s)' % (_show(_join(x[i].tokens[:10]), 50), _where(x[i].tokens[0]))
                                                                      if i < len(x) else 'missing' for x in (eo, en)))))

    # Translation units. A chunk and its partner are compared per pair of an OLD and a NEW unit (a link): the
    # units with the same root file, and those between which a chunk that is in one unit on both sides moved
    # (a header's chunk in the new unit serves the code that came from the old one). A chunk without such a
    # pair is compared in every combination of its units.
    umap = {(r, r) for r in set(to.roots) & set(tn.roots)}
    umap.update((u, v) for c, d in pairs if len(c.where) == 1 == len(d.where) for u in c.where for v in d.where)
    umap = sorted(umap)

    def links(x):
        if x.links is None:
            y = x.mate
            x.links = ([(u, v) for u, v in umap if u in x.where and v in y.where]
                       or [(u, v) for u in x.where for v in y.where])
        return x.links

    def multi(c):
        return len(c.where) > 1 or len(c.mate.where) > 1

    def in_unit(x, u, v):
        if not multi(x):
            return ''
        return ', in the translation unit of %s' % (u if u == v else '%s (NEW: of %s)' % (u, v))

    def equal(k, c):                                    # the chunks of side k (0 OLD, 1 NEW) with the tokens of c
        return groups[c.ident][k] if c.ident in groups else [c]

    def ahead(k, c, x, u):
        """How many chunks equal to c stand before x in a translation unit. A header's chunk is compared in
        two units, and there the same "#define NOMINMAX" at the top of a.cpp and of b.cpp is one thing."""
        hi = x.where[u][1]
        return sum(1 for e in equal(k, c) if u in e.where and e.where[u][0] < hi)

    def after(n):
        return 'after it' if n == 1 else 'after %d like it' % n if n else 'not after it'

    def uses(c, n):                                     # a mention that can mean a namespace-scope name
        return n in to.mentions(c)[1] or (n in c.ids()[1] and free_mention(c, n))

    def seen(s, c):                                     # s stands before c in a translation unit
        return any(u in s.where and s.where[u][0] < w[1] for u, w in c.where.items())

    # State: internal-linkage definitions of which every translation unit has its own copy with its own value
    # (a variable that is not a constant, a function with a static local), and what reaches one of them: an
    # internal-linkage or header chunk that mentions such a name after its definition.
    state, stateful, own = defaultdict(list), set(), set()
    for c, d in pairs:
        if c.internal and not exempt(c):
            if c.kind in ('variable', 'declaration') and not (c.const and c.order != 1):
                own.add(id(c))
            elif not (c.kind == 'function' and any(t.text in ('static', 'thread_local') for t in c.tokens[c.body[0]:c.body[1]])):
                continue
            stateful.add(id(c))
            for n in c.names:
                state[n].append(c)
    grow = [c for c, d in pairs if id(c) not in stateful and c.names and c.kind not in ('define', 'undef')
            and not exempt(c) and (c.internal or multi(c))]
    more = bool(state)
    while more:
        more = False
        for c in grow:
            if id(c) not in stateful and any(
                    uses(c, n) and any(s is not c and (seen(s, c) or seen(s.mate, c.mate)) for s in state[n])
                    for n in to.mentions(c)[0] & state.keys()):
                stateful.add(id(c))
                more = True
                for n in c.names:
                    state[n].append(c)

    so, sn = to.signatures(), tn.signatures()
    # Two definitions with external linkage and other tokens for one name cannot be linked into one program: the
    # tree holds several programs or variants of one, and the tool does not know which file belongs to which.
    # Such a definition must stay in its translation units.
    dup_told = set()
    for k, sigs in enumerate((so, sn)):
        for n, v in sorted(sigs.items()):
            for cs in v.values():
                defs = [c for c in cs if c.kind in ('function', 'variable') and not c.internal and isinstance(c.mate, Chunk)]
                if len({c.ident for c in defs}) > 1:
                    for x, y in ((c, c.mate) if k == 0 else (c.mate, c) for c in defs):
                        if to.units(x) != tn.units(y) and id(x) not in dup_told:
                            dup_told.add(id(x))
                            problems.append(Problem('units', [n], n, '%s has %d definitions with external linkage and other tokens '
                                                    'in %s (%s): they cannot be linked into one program, so the tree holds several '
                                                    'programs or variants and the tool does not know which file belongs to which; '
                                                    'the %s was compiled in %s and now is in %s (%s:%d)' % (
                                                        n, len(defs), ('OLD', 'NEW')[k], ', '.join(sorted({c.file for c in defs})),
                                                        _desc(x), ', '.join(sorted(to.units(x))) or 'no translation unit',
                                                        ', '.join(sorted(tn.units(y))) or 'no translation unit', y.file, y.line)))
    ambiguous = {n for sigs in (so, sn) for n, v in sigs.items()
                 if len(v) > 1 or n.startswith('operator') or any(sig[0] == 'type' for sig in v)}
    wanted = set(ambiguous)
    for c, d in pairs:
        wanted |= c.macros
        if c.internal or (id(c) in stateful and multi(c)):
            wanted |= set(c.names)
    ops = {n: _op_tokens(n) for n in wanted if n.startswith('operator') and not _IDENT.fullmatch(n)}
    mention = defaultdict(list), defaultdict(list)      # by any mention, by mention outside member access
    for c, d in pairs:
        every, via = to.mentions(c)
        for n in every & wanted:
            mention[0][n].append(c)
            if n in via or (n in c.ids()[1] and free_mention(c, n)):
                mention[1][n].append(c)
        if ops:
            used = {t.text for t in c.tokens if t.kind in (PUNCT, IDENT, NUMBER, STRING, CHAR)} if c.kind != 'include' else ()
            for n, texts in ops.items():
                if n not in c.names and (any(x.endswith(n[10:]) for x in used) if texts is None else not texts.isdisjoint(used)):
                    mention[1][n].append(c)

    # units: chunks that are compiled on one side only; state whose number of copies changed
    orphans = defaultdict(list)
    for c, d in pairs:
        if exempt(c):
            continue
        uo, un = to.units(c), tn.units(d)
        if bool(uo) != bool(un):
            orphans[d.file if uo else c.file, bool(uo)].append(c)
        elif id(c) in own and len(uo) != len(un):
            problems.append(Problem('units', c.names, c.name, '%s has internal linkage, so every translation unit that '
                                    'holds it has its own copy: it was in %s, now it is in %d (%s:%d)'
                                    % (_desc(c), _plural(len(uo), 'translation unit'), len(un), d.file, d.line)))
    for (f, was), cs in sorted(orphans.items()):
        problems.append(Problem('units', [f], f, (
            '%s compiled in OLD %s part of no translation unit in NEW, because nobody includes %s (for example %s)' if was else
            '%s part of no translation unit in OLD, because nobody included %s, %s compiled in NEW (for example %s)') % (
                (_plural(len(cs), 'chunk'), 'is' if len(cs) == 1 else 'are', f, _desc(cs[0])) if was else
                (_plural(len(cs), 'chunk'), f, 'is' if len(cs) == 1 else 'are', _desc(cs[0])))))

    # internal/macro: every mention keeps its place relative to the definition, unit by unit. A header's chunk
    # (in several units on both sides) cannot leave a unit; for it only what stands before it counts, and
    # equal definitions count alike (state is looked at below).
    for c, d in pairs:
        for names, users in ((c.macros, mention[0]), (c.names if c.internal else (), mention[1])):
            for n in names:
                for x in users[n]:
                    if x is c:
                        continue
                    y = x.mate
                    header = len(x.where) > 1 and len(y.where) > 1
                    for u, v in links(x):
                        ro, rn = (ahead(0, c, x, u), ahead(1, d, y, v)) if header else (_rel(c, x, u), _rel(d, y, v))
                        if ro != rn if header else (ro ^ rn) & (_AFTER | _BEFORE | _APART):
                            problems.append(Problem('internal/macro', [n], n, '%s mentions %s; it was %s (the %s), now it is %s (%s:%d)%s'
                                                    % (_desc(x), n, *((after(ro), _desc(c), after(rn)) if header else (_say(ro), _desc(c), _say(rn))),
                                                       y.file, y.line, in_unit(x, u, v))))
                            break
        if id(c) in stateful and multi(c):
            # a user of state that is in several units must stay in its unit: there it would use another copy
            for n in c.names:
                for x in mention[1][n]:
                    y = x.mate
                    if x is not c and (len(x.where) == 1 or len(y.where) == 1) and set(x.where) != set(y.where):
                        problems.append(Problem('internal/macro', [n], n, '%s mentions %s, and every translation unit has its own '
                                                'copy of the %s (it is in %d of OLD and %d of NEW); it was in the unit of %s, now it '
                                                'is in the unit of %s (%s:%d)' % (
                                                    _desc(x), n, _desc(c), len(c.where), len(d.where), ', '.join(sorted(x.where)),
                                                    ', '.join(sorted(y.where)), y.file, y.line)))
        if c.context or c.kind in ('define', 'undef') or (c.kind == 'include' and c.path):
            # context: the same chunks follow it. A #define is one for the headers outside the tree that are
            # included after it, and so for the chunks behind those. (ponytail: every #define against every
            # chunk; index the chunks per translation unit if a tree with thousands of macros gets slow)
            narrow = not c.context and c.kind != 'include'

            def differs(x, y, u, v):
                header = len(x.where) > 1 and len(y.where) > 1
                if narrow and x.kind != 'include':
                    if header:
                        return any(to.feeds(e, x, u) for e in equal(0, c)) != any(tn.feeds(e, y, v) for e in equal(1, d))
                    return to.feeds(c, x, u) != tn.feeds(d, y, v)
                if header:
                    return ahead(0, c, x, u) != ahead(1, d, y, v)
                return (_rel(c, x, u) ^ _rel(d, y, v)) & _AFTER
            bad = [x for x, y in pairs if x is not c and any(differs(x, y, u, v) for u, v in links(x))]
            if bad:
                problems.append(Problem('context', [c.name], c.name, '%s no longer in the same place after or '
                                        'before %s, for example %s' % (_plural(len(bad), 'chunk'), _desc(c), _desc(bad[0]))))

    # ambiguous: the declarations of the name that stand before each user stay the same, unit by unit
    for n in sorted(ambiguous):
        for sig in sorted(so[n].keys() | sn[n].keys(), key=repr):
            cs, ds = so[n].get(sig, ()), sn[n].get(sig, ())
            for x in mention[1][n]:
                # a pure declaration means the same whether a type it names is complete or not
                if sig[0] == 'type' and x.kind in ('prototype', 'extern_decl', 'type_decl') and not any(t.text == '=' for t in x.tokens):
                    continue
                y = x.mate
                for u, v in links(x):
                    hi, hj = x.where[u][1], y.where[v][1]
                    co = next((c for c in cs if c is not x and u in c.where and c.where[u][0] < hi), None)
                    dn = next((d for d in ds if d is not y and v in d.where and d.where[v][0] < hj), None)
                    if (co is None) != (dn is None):
                        problems.append(Problem('ambiguous', [n], n, '%s mentions %s, and which of its declarations stand before '
                                                'a user must not change; the one like %s was %s before it, now it is %s (%s:%d)%s' % (
                                                    _desc(x), n, _desc(co or (dn.mate if isinstance(dn.mate, Chunk) else dn)),
                                                    *('visible' if r else 'not visible' for r in (co, dn)),
                                                    y.file, y.line, in_unit(x, u, v))))
                        break

    # include: the files that are not read (headers outside the tree) and stand before a chunk. One that is
    # gone can take a declaration away. A new one counts where the chunk came to another file or unit, and where
    # its #include line is not new: a line that is there on both sides (paired like every chunk) and now stands
    # in front of the chunk. reinclude: such a file can do something each time it is included (pshpack1.h,
    # poppack.h), so how often it is included in front of a chunk must stay the same; that is harmless only if
    # the file has an include guard, which the tool cannot see. The standard library promises it for its headers.
    crossings = {}

    def now_front(u, i, v, j):
        """The header names of the paired chunks with such #includes that are behind the place in OLD and before
        it in NEW."""
        got = crossings.get((u, i, v, j))
        if got is None:
            (_, co, _), (_, cn, nn) = to.outside.get(u, ((), (), ())), tn.outside.get(v, ((), (), ()))
            io = {id(c) for c in co[:i]}
            got = crossings[u, i, v, j] = {h for d, hs in zip(cn[:j], nn) if isinstance(d.mate, Chunk) and u in d.mate.where
                                           and id(d.mate) not in io for h in hs}
        return got
    heads = {}
    for x, y in pairs:
        if exempt(x):
            continue
        for u, v in links(x):
            (i, ho), (j, hn) = to.before(u, x.where[u][1]), tn.before(v, y.where[v][1])
            if ho == hn:
                continue
            came = x.file != y.file or u != v
            new_ = hn.keys() - ho.keys()
            found = ([(h, 0) for h in ho.keys() - hn.keys()] + [(h, 1) for h in new_ if came]
                     + [(h, 2) for h in (new_ & now_front(u, i, v, j) if new_ and not came else ())]
                     + [(h, 3) for h in ho.keys() & hn.keys() if ho[h] != hn[h] and h not in _STD_HEADERS])
            for key_ in found:
                heads.setdefault(key_, []).append((x, u, v, ho[key_[0]], hn[key_[0]]))
            if found:
                break
    for (h, what), xs in sorted(heads.items()):
        x, u, v, was, now = xs[0]
        problems.append(Problem('reinclude' if what == 3 else 'include', [h], h, (
            '%s is no longer included in front of %s, for example %s: what it declares is not seen there any more',
            '%s is now included in front of %s that came to another file or translation unit, for example %s: what it '
            'declares was not seen there before',
            'the #include of %s stood behind %s and now stands in front, for example %s: what it declares or sets was not '
            'seen there before',
            '%%s is not included equally often in front of %%s in OLD and NEW, for example %%s (%d time%s in OLD, %d in NEW). '
            'That changes nothing if the file has an include guard, which the tool cannot see (it does not read the file; '
            'pshpack1.h and poppack.h do something each time they are included)' % (was, 's' * (was != 1), now))[what] % (
                h, _plural(len(xs), 'chunk'), '%s, now %s:%d%s' % (_desc(x), x.mate.file, x.mate.line, in_unit(x, u, v)))))

    # init-order: a start-up chunk stays in its translation units, and behind the start-up chunks it followed
    # (ponytail: every variable against every earlier one of its unit, O(n^2) per unit)
    ordered, told = defaultdict(list), set()
    for v, d in pairs:
        if not v.order:
            continue
        uo, un = to.units(v), tn.units(d)
        if uo != un:
            names, label, kind = _startup(v)
            problems.append(Problem('init-order', names, label, ('%s, %s, moved to %s:%d' % (_desc(v), kind, d.file, d.line))
                                    if v.file != d.file else '%s, %s, is compiled in other translation units now: in %s in OLD, in %s in NEW'
                                    % (_desc(v), kind, ', '.join(sorted(uo)) or 'none', ', '.join(sorted(un)) or 'none')))
        for u, w in v.where.items():
            ordered[u].append((w[0], v))
    for u, vs in ordered.items():
        vs.sort(key=lambda pv: pv[0])
        for i, (_, v) in enumerate(vs):
            d = v.mate
            for n in [n for uu, n in links(v) if uu == u and id(v) not in told]:
                here = d.where[n][0]
                lost = next((w for _, w in vs[:i] if w is not v and (
                    w.mate.where[n][0] > here if n in w.mate.where else v.order == 1)), None)
                if lost:
                    names, label, kind = _startup(v)
                    told.add(id(v))
                    problems.append(Problem('init-order', names, label, '%s, %s, is now initialised before %s%s'
                                            % (_desc(v), kind, _desc(lost), in_unit(v, u, n))))
                    break

    shown = defaultdict(list)
    allowed = 0
    for p in problems:
        if _allowed(p, allow):
            allowed += 1
        else:
            shown[p.rule, p.label].append(p)
    for (rule, label), ps in shown.items():
        rep.diff('PROBLEM %s [%s]%s: %s' % (rule, _show(label), ' %d cases' % len(ps) if len(ps) > 1 else '',
                                            '\n    '.join(p.text for p in ps[:3]) + ('\n    ...' if len(ps) > 3 else '')))
    if shown:
        print('(a PROBLEM is accepted with --allow NAME, NAME as in the square brackets; RULE:NAME accepts it for '
              'that rule only, for example --allow init-order:std::string)')

    regexes = [re.compile(r) for r in a.removed_comments_match or ()]
    comment_diff(rep, [t for s in old.values() for t in s.comments], [t for s in new.values() for t in s.comments],
                 a.ignore_comments, regexes, 'in the tree ')

    print('chunks per kind             OLD    NEW')
    ko, kn = Counter(c.kind for c in oc), Counter(c.kind for c in nc)
    for kind in sorted(ko.keys() | kn.keys()):
        print('  %-22s %6d %6d' % (kind, ko[kind], kn[kind]))
    print('moved between files: %s; in the same file: %d' % (_plural(sum(moved.values()), 'chunk'), stay))
    for (f, g), count in sorted(moved.items()):
        print('  %-30s -> %-30s %6d' % (f, g, count))
    return rep.finish('moves: %d chunks in %s, %d in %s%s' % (
        len(oc), _plural(len(old), 'file'), len(nc), _plural(len(new), 'file'),
        ', %s allowed' % _plural(allowed, 'problem') if allowed else ''))


def _allowed(p, allow):
    return any(n in allow or '%s:%s' % (p.rule, n) in allow for n in p.names)       # no names: never accepted


def _split(values):
    """The entries of comma-separated lists; a comma inside parentheses does not separate."""
    out = []
    for v in values or ():
        depth, cur = 0, ''
        for ch in v + ',':
            depth += (ch == '(') - (ch == ')')
            if ch == ',' and depth <= 0:
                if cur.strip():
                    out.append(cur.strip())
                cur = ''
            else:
                cur += ch
        if cur.strip() or depth:
            raise Usage('--expect-changed: the parentheses do not match in %r' % v)
    return out


def _full(c):
    """file, namespace-qualified name and parameter list of a function chunk."""
    path = [e.replace('inline ', '') for e in c.path if e[:1] not in '#<' and not e.startswith('extern')]
    return c.file, '::'.join(path + [c.name]).replace(' ', ''), _join(c.tokens[c.params[0]:c.params[1]]).replace(',', ', ')


def _designates(entry, c):
    """True if the --expect-changed entry "[FILE:]NAME[(PARAMS)]" can mean the function chunk c."""
    head, par, params = entry.partition('(')
    m = re.match(r'(?:([^:]+):(?!:))?(.*)$', head.strip())
    file, name, plist = _full(c)
    want = ''.join(m.group(2).split())
    return ((m.group(1) is None or m.group(1).strip().replace('\\', '/').lower() == file.lower())
            and (name == want or name.endswith('::' + want))
            and (not par or ''.join((par + params).split()) == ''.join(plist.split())))


def cmd_functions(a):
    rep = Report()
    old, new = load_pair(a.old, a.new)
    preflight(rep, old, new, _names(a.allow_hazard))
    groups = defaultdict(lambda: ([], []))
    others = Counter(), Counter()
    first = {}
    trees = []
    for k, (side, label) in enumerate(((old, 'OLD'), (new, 'NEW'))):
        # Tree: the internal linkage that a definition does not show (an earlier static prototype, a macro)
        trees.append(Tree(rep, side, label))
        for c, top in _flat(trees[k].chunks):
            if c.kind == 'unclassified' and not top:
                rep.diff('CANNOT CLASSIFY %s %s:%d (inside a conditional block): %s' % (label, c.file, c.line, c.note))
            if c.kind == 'function':
                groups[c.path, c.name, c.ident[1][c.params[0]:c.params[1]]][k].append(c)
            elif top and c.kind not in EXEMPT:
                others[k][c.ident] += 1
                first.setdefault((k, c.ident), c)
    # A file that is included inside a block is part of the code around its #include (the statements of a
    # function body): it must be the same on both sides. So must a file without a C/C++ extension that an
    # #include names: nobody has read what it holds.
    allow = _names(a.allow_hazard)
    for f, where in _embedded_changed(*trees, old, new):
        if f not in allow:
            rep.diff('CANNOT JUDGE %s: it is included inside a block (%s) or by a file that is, so it is part of the code '
                     'around that #include, and it is not the same in OLD and NEW. Accept with --allow-hazard %s' % (f, where, f))
    for tree in trees if _differ(old, new) else ():
        for t, inside in tree.computed.values():
            if inside:
                rep.diff('CANNOT JUDGE %s %s: %s inside a block has no header name, so the tool cannot tell which file is '
                         'part of the code there' % (tree.label, _where(t), _show(t.text)))
    for f in sorted(old.other.keys() | new.other.keys()):
        if f not in old.other or f not in new.other or _bytes(old.other[f]) != _bytes(new.other[f]):
            if f in allow or not (f in included_others(old) or f in included_others(new)):
                print('other file, not part of the verdict: %s is not the same on both sides (no C/C++ extension%s)'
                      % (f, '' if f in allow else ', no #include names it'))
            else:
                rep.diff('CANNOT JUDGE %s: an #include names this file, it has no C/C++ extension (so the tool does not read '
                         'it) and it is not the same in OLD and NEW: it can hold the code of a function. Accept with '
                         '--allow-hazard %s' % (f, f))

    def alike(c, d):                                    # the same tokens, and the #includes inside name the same files
        return c.ident == d.ident and c.embeds == d.embeds
    same, changed, gone, added = [], [], [], []
    for olds, news in groups.values():
        news = list(news)
        # File-local functions of the same name in several files are different functions: matched by file. Others
        # are matched in their own file first (two programs in one tree can each have a "run"), then in another.
        local = len(olds) + len(news) > 2 and any(c.internal for c in olds + news)
        for step in range(4):           # same file: identical, changed; another file: identical, changed
            rest = []
            for c in olds:
                d = None if step > 1 and local else next((d for d in news if (step > 1 or d.file == c.file)
                                                          and (step % 2 == 1 or alike(c, d))), None)
                if d:
                    news.remove(d)
                    (changed.append((c, d)) if step % 2 else same.append(c))
                else:
                    rest.append(c)
            olds = rest
        gone += olds
        added += news
    for c, d in changed:
        ck, dk = list(c.ident[1]), list(d.ident[1])
        head = ck[:c.body[0]] != dk[:d.body[0]]
        body = ck[c.body[0]:] != dk[d.body[0]:]
        print('CHANGED %s: %s / NEW %s:%d' % ('head' * head + (' and ' * head + 'body') * body or 'the file that an #include inside it names',
                                             _desc(c), d.file, d.line))
        show_diff(c.tokens, ck, d.tokens, dk, 3)
    for label, chunks in (('OLD', gone), ('NEW', added)):
        for c in chunks:
            rep.diff('ONLY IN %s: %s %s' % (label, _desc(c), _show(_join(c.tokens[c.params[0]:c.params[1]]), 70)))
    what = 'functions: %d identical, %d changed, %d only in OLD, %d only in NEW' % (len(same), len(changed), len(gone), len(added))
    print(what)
    only = (others[0] - others[1], others[1] - others[0])
    print('other chunks, not part of the verdict: %d unchanged, %d only in OLD, %d only in NEW' % (
        sum((others[0] & others[1]).values()), sum(only[0].values()), sum(only[1].values())))
    for k, label in ((0, 'OLD'), (1, 'NEW')):
        for ident in list(only[k])[:20]:
            print('  only in %s: %s' % (label, _desc(first[k, ident])))
        if len(only[k]) > 20:
            print('  ... and %d more only in %s' % (len(only[k]) - 20, label))
    if a.expect_changed is None:
        if changed:
            rep.diff('%s changed' % _plural(len(changed), 'function'))
        return rep.finish(what)
    # each entry names exactly one function of OLD, and exactly the named functions changed
    known = same + [c for c, d in changed] + gone
    want = _split(a.expect_changed)
    named = set()
    for entry in want:
        hits = [c for c in known if _designates(entry, c)]
        if len({_full(c) for c in hits}) > 1:
            rep.diff('EXPECTED TO CHANGE, BUT WHICH ONE: %s names %d functions; write FILE:NAME or NAME(PARAMETERS): %s' % (
                _show(entry), len(hits), ', '.join('%s:%s%s' % _full(c) for c in hits[:6])))
        elif not any(c is x for c in hits for x, _ in changed):
            rep.diff('EXPECTED TO CHANGE BUT DID NOT: ' + _show(entry))
        named |= {id(c) for c in hits}
    for c, d in changed:
        if id(c) not in named:
            rep.diff('CHANGED BUT NOT EXPECTED: %s (%s:%s%s)' % (_show(c.name), *_full(c)))
    return rep.finish(what + ', expected to change: ' + (', '.join(want) or 'none'))


def cmd_chunks(a):
    kinds, bad, inner_bad, count = Counter(), 0, 0, 0
    for p in a.paths:
        for k, src in sorted(load(p).items()):
            count += 1
            for f, line, msg in src.issues:
                print('CANNOT JUDGE %s:%d: %s' % (f, line, msg))
                bad += 1
            for c, top in _flat(src.chunks):
                if top:
                    kinds[c.kind] += 1
                    if a.list:
                        print('%s:%d %s %s%s%s' % (c.file, c.line, c.kind, _show(c.name), ' [internal]' * c.internal,
                                                   ' in ' + ' / '.join(c.path) if c.path else ''))
                if c.kind == 'unclassified':
                    print('UNCLASSIFIED %s:%d%s: %s' % (c.file, c.line, '' if top else ' (inside a conditional block)', c.note))
                    bad, inner_bad = bad + top, inner_bad + (not top)
    for kind, n in sorted(kinds.items()):
        print('%-18s %6d' % (kind, n))
    print('TOKDIFF: CHUNKS %d in %s, %d unclassified or unjudged%s' % (
        sum(kinds.values()), _plural(count, 'file'), bad,
        ', %d unclassified inside conditional blocks' % inner_bad if inner_bad else ''))
    return 1 if bad else 0


def main(argv=None):
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, 'reconfigure'):
            stream.reconfigure(errors='backslashreplace')
    ap = argparse.ArgumentParser(prog='tokdiff.py', description='Token-level proof that a C++ change only '
                                 'reformatted, moved or renamed code. The module docstring is the manual.')
    sub = ap.add_subparsers(dest='command', required=True)

    def command(name, fn, *args, comments=False):
        p = sub.add_parser(name)
        p.set_defaults(fn=fn, ignore_comments=False, removed_comments_match=None)
        for arg in args:
            p.add_argument(arg, nargs='+' if arg == 'paths' else None)
        p.add_argument('--allow-hazard', action='append', metavar='NAME')
        p.add_argument('--max-diffs', type=int, default=10, metavar='N', help='places shown per file (10)')
        if comments:
            p.add_argument('--ignore-comments', action='store_true')
            p.add_argument('--removed-comments-match', action='append', metavar='REGEX')
        return p

    command('same', cmd_same, 'old', 'new', comments=True)
    command('moves', cmd_moves, 'old', 'new', comments=True).add_argument('--allow', action='append', metavar='NAME')
    command('functions', cmd_functions, 'old', 'new').add_argument('--expect-changed', action='append', metavar='NAMES')
    command('rename-check', cmd_rename_check, 'map', 'old', 'new', comments=True).add_argument(
        '--allow-existing', action='append', metavar='NAME')
    command('rename', cmd_rename, 'map', 'paths').add_argument('--allow-existing', action='append', metavar='NAME')
    command('chunks', cmd_chunks, 'paths').add_argument('--list', action='store_true')
    try:
        a = ap.parse_args(argv)
    except SystemExit as e:                             # argparse has printed the usage
        if e.code:
            print('TOKDIFF: ERROR usage, see the message above')
        return e.code
    try:
        if a.removed_comments_match and not a.ignore_comments:
            raise Usage('--removed-comments-match needs --ignore-comments')
        return a.fn(a)
    except (Usage, re.error) as e:
        print('TOKDIFF: ERROR %s' % e)
        return 2
    except Exception:
        import traceback
        traceback.print_exc()
        print('TOKDIFF: ERROR internal error, see the traceback above')
        return 2


if __name__ == '__main__':
    sys.exit(main())
