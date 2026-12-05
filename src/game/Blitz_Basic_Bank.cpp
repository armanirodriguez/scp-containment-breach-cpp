// Machine-translated from Blitz_Basic_Bank.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// ----------------------------------------------------------------------
// -- Blitz_Basic_Bank.bb
// --
// -- PeekString, PokeString and DumpBank (for debugging).
// --
// -- Version : 1.1
// -- Licence : Public Domain
// -- Homepage: http://www.sodaware.net/dev/blitz/
// ----------------------------------------------------------------------

// ;; <summary>Pokes a NULL terminated string to a bank.</summary>
// ;; <param name="bankHandle">Bank handle to poke to.</param>
// ;; <param name="offset">Offset in bytes that the poke operation will be started at.</param>
// ;; <param name="value">The string to poke.</param>
// ;; <remarks>If the end of the bank is reached, string will still end with a NULL byte.</remarks>
// ;; <subsystem>Blitz.Bank</subsystem>
void PokeString(int bankHandle, int offset, const std::string &value) {
	int stringPos = 1;
	int bankPos = offset + stringPos - 1;
	int bankLength = BankSize(bankHandle) - 1;

	while (stringPos <= Len(value) && bankPos < bankLength) {
		PokeByte(bankHandle, bankPos, Asc(Mid(value, stringPos, 1)));

		// Move to next char
		bankPos++;
		stringPos++;
	}

	// Add the null byte to end of string
	PokeByte(bankHandle, bankPos, 0);

}

// ;; <summary>Reads a string from a memory bank.</summary>
// ;; <param name="bankHandle">Bank handle to peek from.</param>
// ;; <param name="offset">Offset in bytes that the peek operation will be started at.</param>
// ;; <returns>The Peeked string.</returns>
// ;; <subsystem>Blitz.Bank</subsystem>
std::string PeekString(int bankHandle, int offset) {
	int bankPos = offset;
	int bankLength = BankSize(bankHandle);
	std::string peekedString = "";
	int endFound = 0;
	int currentByte = 0;

	while (bankPos < bankLength && endFound == 0) {
		currentByte = PeekByte(bankHandle, bankPos);

		if (currentByte == 0) {
			endFound = 1;
		} else {
			peekedString += Chr(currentByte);
		}

		bankPos++;
	}

	return peekedString;

}

// ;; <summary>Dumps the contents of a bank to the debuglog. Useful for examining the contents of a bank.</summary>
// ;; <param name="bankHandle">Handle of the bank to dump.</param>
// ;; <param name="rowSize">Optional value to control the length of a dumped row.</param>
// ;; <subsystem>Blitz.Bank</subsystem>
void DumpBank(int bankHandle, int rowSize) {
	int i = 0;

	std::string dumpString = "";
	std::string ascString = "";

	// Header
	DebugLog("Bank Size: " + bbStr(BankSize(bankHandle)));
	for (i = 0; i <= BankSize(bankHandle) - 1; i++) {
		// Dump is raw data (as hex), asc is the ascii data
		dumpString = dumpString + Right(Hex(PeekByte(bankHandle, i)), 2) + " ";
		ascString += Chr(PeekByte(bankHandle, i));

		// Dump the line if we're at the end of the row
		if (i % rowSize == rowSize - 1) {
			DebugLog(dumpString + "   " + ascString);
			dumpString = "";
			ascString = "";
		}
	}

	// Any extra data not dumped.
	DebugLog(dumpString + "   " + ascString);

}
