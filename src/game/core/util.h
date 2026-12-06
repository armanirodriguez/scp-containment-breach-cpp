#pragma once

void PokeString(int bankHandle, int offset, const std::string &value);
std::string PeekString(int bankHandle, int offset);
void DumpBank(int bankHandle, int rowSize = 16);
std::string File_GetDirName(std::string path);
std::string File_GetFileName(const std::string &path);
std::string File_GetExtension(const std::string &fileName);
std::string File_ConvertSlashes(const std::string &fileName);
std::string File_SplitAfterChar(const std::string &fileName, const std::string &char_);
