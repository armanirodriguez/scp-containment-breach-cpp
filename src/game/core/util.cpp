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

// Machine-translated from Blitz_File_FileName.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.

// ----------------------------------------------------------------------
// -- Blitz_File_FileName.bb
// --
// -- Functions for finding out the names of files, directories
// -- and their extensions.
// --
// -- Author  : Phil Newton (http://www.sodaware.net/)
// -- Licence : Free to use & modify. Credit appreciated but not required.
// -- Version : 1.1
// ----------------------------------------------------------------------

// --------------------------------------------------
// -- API Functions
// --------------------------------------------------

// File_GetDirName
// File_GetFileName
// File_GetExtension

// ;; <summary>Returns the directory name component of path.</summary>
// ;; <param name="path">The path to use.</param>
// ;; <remarks>A version of PHP's "dirname" function.</remarks>
// ;; <returns>The directory name from a path.</returns>
// ;; <example>File_GetDirName$("c:\my-dir\another-dir\file.txt") will return ""c:\my-dir\another-dir\"</example>
// ;; <subsystem>Blitz.File</subsystem>
std::string File_GetDirName(std::string path) {
	// Strip trailing slashes & return the part of the path that isn't the filename
	if ((Right(path, 1) == "/") | (Right(path, 1) == "\\")) path = Left(path, Len(path) - 1);
	return Left(path, Len(path) - Len(File_GetFileName(path)));
}

// ;; <summary>Returns the file name component of a path.</summary>
// ;; <param name="path">The path to use.</param>
// ;; <remarks>A version of PHP's "basename" function.</remarks>
// ;; <returns>The file name from a path, or "" if not found</returns>
// ;; <example>File_GetFileName$("c:\my-dir\another-dir\file.txt") will return "file.txt"</example>
// ;; <subsystem>Blitz.File</subsystem>
std::string File_GetFileName(const std::string &path) {
	if (path == "") return "";

	std::string fileName = File_SplitAfterChar(File_ConvertSlashes(path), "/");
	if (fileName == "") fileName = path;

	return fileName;
}

// ;; <summary>Returns the extension part of a filename.</summary>
// ;; <param name="fileName">The file name to get the extension of.</param>
// ;; <remarks>Will return text after the final "." character.</remarks>
// ;; <returns>The file extension found, or "" if not found.</returns>
// ;; <example>File_GetFileName$("c:\my-dir\another-dir\file.txt") will return "txt"</example>
// ;; <subsystem>Blitz.File</subsystem>
std::string File_GetExtension(const std::string &fileName) {
	return File_SplitAfterChar(File_ConvertSlashes(fileName), ".");
}

// --------------------------------------------------
// -- Utility Functions
// --------------------------------------------------

// ;; <summary>Convert backslashes in a filename to forward slashes.</summary>
// ;; <param name="fileName">The filename to convert.</param>
// ;; <returns>Filename with only forward slashes.</returns>
// ;; <subsystem>Blitz.File</subsystem>
std::string File_ConvertSlashes(const std::string &fileName) {
	return Replace(fileName, "\\", "/");
}

// ;; <summary>Gets the remainder of a string after the last instance of a character "char" has been reached.</summary>
// ;; <param name="fileName">The file name to split.</param>
// ;; <param name="char">The character to look for.</param>
// ;; <returns>The remainder of the string after char, or "" if not found.</returns>
// ;; <subsystem>Blitz.File</subsystem>
std::string File_SplitAfterChar(const std::string &fileName, const std::string &char_) {
	int stringPos = 0;

	std::string afterChar = "";

	// Start at the end of the name, and look for the char
	for (stringPos = Len(fileName); stringPos >= 1; stringPos--) {
		if (Mid(fileName, stringPos, 1) == char_) {
			afterChar = Right(fileName, Len(fileName) - stringPos);
			break;
		}
	}

	return afterChar;
}
