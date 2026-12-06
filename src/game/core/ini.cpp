#include "game.h"

std::string ReadINILine(bbRef<INIFile> file) {
	int rdbyte = 0;
	int firstbyte = 1;
	int offset = file->bankOffset;
	int bank = file->bank;
	std::string retStr = "";
	rdbyte = PeekByte(bank, offset);
	while ((firstbyte | int(rdbyte != 13 && rdbyte != 10)) & int(offset < file->size)) {
		rdbyte = PeekByte(bank, offset);
		if (rdbyte != 13 && rdbyte != 10) {
			firstbyte = 0;
			retStr += Chr(rdbyte);
		}
		offset++;
	}
	file->bankOffset = offset;
	return retStr;
}

std::string UpdateINIFile(const std::string &filename) {
	bbRef<INIFile> k;
	bbRef<INIFile> file = nullptr;
	for (k = bbFirst<INIFile>(); k != nullptr; k = bbAfter(k)) {
		if (k->name == Lower(filename)) {
			file = k;
		}
	}

	if (file == nullptr) return "";

	if (file->bank != 0) FreeBank(file->bank);
	int f = ReadFile(file->name);
	int fleSize = 1;
	while (fleSize < FileSize(file->name)) {
		fleSize *= 2;
	}
	file->bank = CreateBank(fleSize);
	file->size = 0;
	while (!Eof(f)) {
		PokeByte(file->bank, file->size, ReadByte(f));
		file->size++;
	}
	CloseFile(f);
	return "";
}

std::string GetINIString(std::string file, std::string section, std::string parameter, std::string defaultvalue) {
	bbRef<INIFile> k;
	std::string TemporaryString = "";

	bbRef<INIFile> lfile = nullptr;
	for (k = bbFirst<INIFile>(); k != nullptr; k = bbAfter(k)) {
		if (k->name == Lower(file)) {
			lfile = k;
		}
	}

	if (lfile == nullptr) {
		DebugLog("CREATE BANK FOR " + file);
		lfile = bbNew<INIFile>();
		lfile->name = Lower(file);
		lfile->bank = 0;
		UpdateINIFile(lfile->name);
	}

	lfile->bankOffset = 0;

	section = Lower(section);

	// While Not Eof(f)
	while (lfile->bankOffset < lfile->size) {
		std::string strtemp = ReadINILine(lfile);
		if (Left(strtemp, 1) == "[") {
			strtemp = Lower(strtemp);
			if (Mid(strtemp, 2, Len(strtemp) - 2) == section) {
				do {
					TemporaryString = ReadINILine(lfile);
					if (Lower(Trim(Left(TemporaryString, bbInt(Max(float(Instr(TemporaryString, "=") - 1), 0.0f))))) == Lower(parameter)) {
						// CloseFile f
						return Trim(Right(TemporaryString, Len(TemporaryString) - Instr(TemporaryString, "=")));
					}
				} while (!(Left(TemporaryString, 1) == "[" || lfile->bankOffset >= lfile->size));

				// CloseFile f
				return defaultvalue;
			}
		}
	}

	return defaultvalue;
}

int GetINIInt(std::string file, std::string section, std::string parameter, int defaultvalue) {
	std::string txt = GetINIString(file, section, parameter, bbStr(defaultvalue));
	if (Lower(txt) == "true") {
		return 1;
	} else if (Lower(txt) == "false") {
		return 0;
	} else {
		return bbInt(txt);
	}
	return 0;
}

float GetINIFloat(std::string file, std::string section, std::string parameter, float defaultvalue) {
	return bbFloat(GetINIString(file, section, parameter, bbStr(defaultvalue)));
}

std::string GetINIString2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue) {
	std::string TemporaryString = "";
	int f = ReadFile(file);

	int n = 0;
	while (!Eof(f)) {
		std::string strtemp = ReadLine(f);
		n++;
		if (n == start) {
			do {
				TemporaryString = ReadLine(f);
				if (Lower(Trim(Left(TemporaryString, bbInt(Max(float(Instr(TemporaryString, "=") - 1), 0.0f))))) == Lower(parameter)) {
					CloseFile(f);
					return Trim(Right(TemporaryString, Len(TemporaryString) - Instr(TemporaryString, "=")));
				}
			} while (!(int(Left(TemporaryString, 1) == "[") | Eof(f)));
			CloseFile(f);
			return defaultvalue;
		}
	}

	CloseFile(f);

	return defaultvalue;
}

int GetINIInt2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue) {
	std::string txt = GetINIString2(file, start, parameter, defaultvalue);
	if (Lower(txt) == "true") {
		return 1;
	} else if (Lower(txt) == "false") {
		return 0;
	} else {
		return bbInt(txt);
	}
	return 0;
}

int GetINISectionLocation(const std::string &file, std::string section) {
	int Temp = 0;
	int f = ReadFile(file);

	section = Lower(section);

	int n = 0;
	int prefixLine = 0;
	while (!Eof(f)) {
		std::string strtemp = ReadLine(f);
		n++;
		if (Left(strtemp, 1) == "[") {
			strtemp = Lower(strtemp);
			// A section [A|B|C] with a name equal to the input wins. The original took the first section where the
			// input starts a name ("me" gave [Iron|Steel|Metal...]) and skipped a section where the input first
			// appears inside another name ("106" in "SCP-106|106"). That rule stays as the fallback: the SCP-294
			// keypad cuts long names to 15 characters.
			size_t close = strtemp.find(']');
			std::string names = strtemp.substr(1, close == std::string::npos ? std::string::npos : close - 1);
			for (size_t start = 0;;) {
				size_t bar = names.find('|', start);
				if (Trim(names.substr(start, bar == std::string::npos ? std::string::npos : bar - start)) == section) {
					CloseFile(f);
					return n;
				}
				if (bar == std::string::npos) break;
				start = bar + 1;
			}
			Temp = Instr(strtemp, section);
			if (Temp > 0 && prefixLine == 0) {
				if ((Mid(strtemp, Temp - 1, 1) == "[") | (Mid(strtemp, Temp - 1, 1) == "|")) {
					prefixLine = n;
				}
			}
		}
	}

	CloseFile(f);
	return prefixLine;
}

int PutINIValue(const std::string &file, std::string INI_sSection, std::string INI_sKey, std::string INI_sValue) {
	// Returns: True (Success) Or False (Failed)

	INI_sSection = "[" + Trim(INI_sSection) + "]";
	std::string INI_sUpperSection = Upper(INI_sSection);
	INI_sKey = Trim(INI_sKey);
	INI_sValue = Trim(INI_sValue);
	std::string INI_sFilename = file;

	// Retrieve the INI Data (If it exists)

	std::string INI_sContents = INI_FileToString(INI_sFilename);

	// (Re)Create the INI file updating/adding the SECTION, KEY And VALUE

	int INI_bWrittenKey = 0;
	int INI_bSectionFound = 0;
	std::string INI_sCurrentSection = "";

	int INI_lFileHandle = WriteFile(INI_sFilename);
	if (INI_lFileHandle == 0) return 0; // Create file failed!

	int INI_lOldPos = 1;
	int INI_lPos = Instr(INI_sContents, Chr(0));

	while (INI_lPos != 0) {
		std::string INI_sTemp = Mid(INI_sContents, INI_lOldPos, INI_lPos - INI_lOldPos);

		if (INI_sTemp != "") {
			if ((Left(INI_sTemp, 1) == "[") & (Right(INI_sTemp, 1) == "]")) {
				// Process SECTION

				if (INI_sCurrentSection == INI_sUpperSection && INI_bWrittenKey == 0) {
					INI_bWrittenKey = INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
				}
				INI_sCurrentSection = Upper(INI_CreateSection(INI_lFileHandle, INI_sTemp));
				if (INI_sCurrentSection == INI_sUpperSection) INI_bSectionFound = 1;

			} else {
				if (Left(INI_sTemp, 1) == ":") {
					WriteLine(INI_lFileHandle, INI_sTemp);
				} else {
					// KEY=VALUE
					int lEqualsPos = Instr(INI_sTemp, "=");
					if (lEqualsPos != 0) {
						if ((INI_sCurrentSection == INI_sUpperSection) & (Upper(Trim(Left(INI_sTemp, lEqualsPos - 1))) == Upper(INI_sKey))) {
							if (INI_sValue != "") INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
							INI_bWrittenKey = 1;
						} else {
							WriteLine(INI_lFileHandle, INI_sTemp);
						}
					}
				}
			}
		}

		// Move through the INI file...

		INI_lOldPos = INI_lPos + 1;
		INI_lPos = Instr(INI_sContents, Chr(0), INI_lOldPos);
	}

	// KEY wasn;t found in the INI file - Append a New SECTION If required And create our KEY=VALUE Line

	if (INI_bWrittenKey == 0) {
		if (INI_bSectionFound == 0) INI_CreateSection(INI_lFileHandle, INI_sSection);
		INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
	}

	CloseFile(INI_lFileHandle);

	return 1; // Success
}

std::string INI_FileToString(const std::string &INI_sFilename) {
	std::string INI_sString = "";
	int INI_lFileHandle = ReadFile(INI_sFilename);
	if (INI_lFileHandle != 0) {
		while (!Eof(INI_lFileHandle)) {
			INI_sString = INI_sString + ReadLine(INI_lFileHandle) + Chr(0);
		}
		CloseFile(INI_lFileHandle);
	}
	return INI_sString;
}

std::string INI_CreateSection(int INI_lFileHandle, const std::string &INI_sNewSection) {
	if (FilePos(INI_lFileHandle) != 0) WriteLine(INI_lFileHandle, ""); // Blank Line between sections
	WriteLine(INI_lFileHandle, INI_sNewSection);
	return INI_sNewSection;
}

int INI_CreateKey(int INI_lFileHandle, const std::string &INI_sKey, const std::string &INI_sValue) {
	WriteLine(INI_lFileHandle, INI_sKey + " = " + INI_sValue);
	return 1;
}
