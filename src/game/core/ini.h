#pragma once

// --------------------------------------- INI-functions -------------------------------------------------------

struct INIFile : bbObj {
	std::string name;
	int bank = 0;
	int bankOffset = 0; // Blitz3D ignores the Field initialiser "= 0"
	int size = 0;
};

std::string ReadINILine(bbRef<INIFile> file);
std::string UpdateINIFile(const std::string &filename);
std::string GetINIString(std::string file, std::string section, std::string parameter, std::string defaultvalue = "");
int GetINIInt(std::string file, std::string section, std::string parameter, int defaultvalue = 0);
float GetINIFloat(std::string file, std::string section, std::string parameter, float defaultvalue = 0.0f);
std::string GetINIString2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue = "");
int GetINIInt2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue = "");
int GetINISectionLocation(const std::string &file, std::string section);
int PutINIValue(const std::string &file, std::string INI_sSection, std::string INI_sKey, std::string INI_sValue);
std::string INI_FileToString(const std::string &INI_sFilename);
std::string INI_CreateSection(int INI_lFileHandle, const std::string &INI_sNewSection);
int INI_CreateKey(int INI_lFileHandle, const std::string &INI_sKey, const std::string &INI_sValue);
