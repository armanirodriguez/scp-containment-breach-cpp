// SaveWriter and SaveReader (save/save_io.h) against the engine's WriteInt, WriteFloat, WriteByte and WriteString,
// on files in a temporary directory.
#include "check.h"
#include "game.h"

#include <bit>
#include <climits>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <process.h>

namespace fs = std::filesystem;

namespace {

const int kInts[] = {0, 1, -1, 113, 994, INT_MIN, INT_MAX};
const float kFloats[] = {0.0f, -0.0f, 1.5f, -2.25e-39f, 8.0f * 0.00390625f, std::numeric_limits<float>::infinity(),
    std::bit_cast<float>(0x7fc00001)};
const int kBytes[] = {0, 1, 66, 255, 256, 300, -1};
const std::string kStrings[] = {"", "a", "Saves\\roundtrip\\", std::string("n\0ul\xe9", 5), std::string(1000, 'x')};

std::string bytes(const fs::path &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// The same values in the same order, once through the overloads of SaveWriter, once through the engine.
void writeAll(SaveWriter &w) {
	for (int v : kInts) WriteInt(w, v);
	for (float v : kFloats) WriteFloat(w, v);
	for (int v : kBytes) WriteByte(w, v);
	for (const std::string &v : kStrings) WriteString(w, v);
}

void writeAll(int f) {
	for (int v : kInts) WriteInt(f, v);
	for (float v : kFloats) WriteFloat(f, v);
	for (int v : kBytes) WriteByte(f, v);
	for (const std::string &v : kStrings) WriteString(f, v);
}

} // namespace

void testSaveIo() {
	fs::path dir = fs::temp_directory_path() / ("scpcb_save_io_test_" + std::to_string(_getpid()));
	std::error_code ec;
	fs::remove_all(dir, ec);
	fs::create_directories(dir);
	const std::string ours = (dir / "writer.txt").string(), engine = (dir / "engine.txt").string();

	SaveWriter w{WriteFile(ours)};
	check(w.file != 0, "WriteFile opens the file of the SaveWriter");
	writeAll(w);
	CloseFile(w.file);
	int f = WriteFile(engine);
	writeAll(f);
	CloseFile(f);
	const std::string a = bytes(ours), b = bytes(engine);
	check(!a.empty() && a == b, "SaveWriter writes the bytes of WriteInt, WriteFloat, WriteByte and WriteString");

	// the format itself, independent of the engine
	check(a.substr(0, 8) == std::string("\0\0\0\0\1\0\0\0", 8), "an int is 4 bytes, little-endian");
	check(a.substr(12, 4) == std::string("\x71\0\0\0", 4), "113 is 71 00 00 00");
	const size_t floats = sizeof(kInts), bytesAt = floats + sizeof(kFloats);
	check(a.substr(floats + 8, 4) == std::string("\0\0\xc0\x3f", 4), "1.5f is its IEEE bits, little-endian");
	check(a.substr(bytesAt, 7) == std::string("\0\x01\x42\xff\0\x2c\xff", 7), "a byte is the low 8 bits of the int");
	check(a.substr(bytesAt + 7, 9) == std::string("\0\0\0\0\1\0\0\0a", 9), "a string is its length and its bytes");
	check(a.size() == bytesAt + 7 + 4 * std::size(kStrings) + 0 + 1 + 16 + 5 + 1000, "nothing else is written");

	SaveReader r{ReadFile(ours)};
	check(r.file != 0, "ReadFile opens the file of the SaveReader");
	bool same = true;
	for (int v : kInts) same &= ReadInt(r) == v;
	for (float v : kFloats) same &= std::bit_cast<unsigned>(ReadFloat(r)) == std::bit_cast<unsigned>(v);
	for (int v : kBytes) same &= ReadByte(r) == (v & 255);
	for (const std::string &v : kStrings) same &= ReadString(r) == v;
	check(same, "SaveReader reads back what SaveWriter wrote, floats bit for bit, bytes as their low 8 bits");
	check(ReadInt(r) == 0 && ReadFloat(r) == 0.0f && ReadByte(r) == 0 && ReadString(r).empty(),
	    "past the end SaveReader gives 0 and \"\", as the engine does");
	CloseFile(r.file);

	fs::remove_all(dir, ec);
	check(!fs::exists(dir), "the temporary directory is gone");
}
