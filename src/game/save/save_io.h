#pragma once

// The streams of save.txt: SaveGame writes through a SaveWriter, LoadGame and LoadGameQuick read through a
// SaveReader. They are thin wrappers over a stream of WriteFile / ReadFile and encode exactly as the Blitz commands
// do, because they call them: an int and a float as 4 bytes little-endian, a byte as the low 8 bits of the int,
// a string as its length (an int) and its bytes. The overloads take the names of the commands, so the translated
// code reads as before ("WriteInt(f, PlayTime)"); the caller opens and closes the stream (CloseFile(f.file)).
struct SaveWriter {
	int file = 0;
};

struct SaveReader {
	int file = 0;
};

inline void WriteInt(SaveWriter &w, int v) {
	WriteInt(w.file, v);
}
inline void WriteFloat(SaveWriter &w, float v) {
	WriteFloat(w.file, v);
}
inline void WriteByte(SaveWriter &w, int v) {
	WriteByte(w.file, v);
}
inline void WriteString(SaveWriter &w, const std::string &s) {
	WriteString(w.file, s);
}

inline int ReadInt(SaveReader &r) {
	return ReadInt(r.file);
}
inline float ReadFloat(SaveReader &r) {
	return ReadFloat(r.file);
}
inline int ReadByte(SaveReader &r) {
	return ReadByte(r.file);
}
inline std::string ReadString(SaveReader &r) {
	return ReadString(r.file);
}
