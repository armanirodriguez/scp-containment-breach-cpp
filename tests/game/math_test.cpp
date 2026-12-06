// The game's small math helpers (core/math.cpp). They are pure functions, so they need no engine.
#include "check.h"
#include "game.h"

void testMath() {
	check(Min(2.0f, 3.0f) == 2.0f, "Min gives the smaller value");
	check(Max(2.0f, 3.0f) == 3.0f, "Max gives the larger value");

	check(WrapAngle(-90.0f) == 270.0f, "WrapAngle lifts a negative angle into 0..360");
	check(WrapAngle(725.0f) == 5.0f, "WrapAngle takes whole turns off");
	check(WrapAngle(360.0f) == 0.0f, "WrapAngle maps 360 to 0");
	// Blitz semantics: NaN = x is true, so the test for infinity catches NaN too (CONVENTIONS.md 4.2).
	check(WrapAngle(INFINITY_) == 0.0f, "WrapAngle maps infinity to 0");
	check(WrapAngle(NAN_) == 0.0f, "WrapAngle maps NaN to 0");

	// angleDist is the signed shortest way from the second angle to the first.
	check(angleDist(90.0f, 45.0f) == 45.0f, "angleDist of a plain difference");
	check(angleDist(10.0f, 350.0f) == 20.0f, "angleDist goes forwards through 0");
	check(angleDist(350.0f, 10.0f) == -20.0f, "angleDist goes backwards through 0");
}
