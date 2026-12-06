#include "game.h"

std::string Piece(std::string s, int entry, const std::string &char_) {
	int n = 0, p = 0;
	std::string a;
	while (Instr(s, char_ + char_)) {
		s = Replace(s, char_ + char_, char_);
	}
	for (n = 1; n <= entry - 1; n++) {
		p = Instr(s, char_);
		s = Right(s, Len(s) - p);
	}
	p = Instr(s, char_);
	if (p < 1) {
		a = s;
	} else {
		a = Left(s, p - 1);
	}
	return a;
}
