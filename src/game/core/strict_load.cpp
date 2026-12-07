#include "game.h"

// basic wrapper functions that check to make sure that the file exists before attempting to load it, raises an RTE if it doesn't
// more informative alternative to MAVs outside of debug mode, makes it immiediately obvious whether or not someone is loading resources
// likely to cause more crashes than 'clean' CB, as this prevents anyone from loading any assets that don't exist, regardless if they are ever used
// added zero checks since blitz load functions return zero sometimes even if the filetype exists
eng::Image LoadImage_Strict(const std::string &file) {
	int tmp = 0, tmp2 = 0;
	if (FileType(file) != 1) RuntimeError("Image " + Chr(34) + file + Chr(34) + " missing. ");
	tmp = LoadImage(file);
	return eng::Image(tmp);
	// attempt to load the image again
	if (tmp == 0) tmp2 = LoadImage(file);
	DebugLog("Attempting to load again: " + file);
	return eng::Image(tmp2);
}

eng::Entity LoadMesh_Strict(const std::string &File, eng::Entity parent) {
	int tmp = 0;
	if (FileType(File) != 1) RuntimeError("3D Mesh " + File + " not found.");
	tmp = LoadMesh(File, parent);
	if (tmp == 0) RuntimeError("Failed to load 3D Mesh: " + File);
	return eng::Entity(tmp);
}

eng::Entity LoadAnimMesh_Strict(const std::string &File, eng::Entity parent) {
	int tmp = 0;
	DebugLog(File);
	if (FileType(File) != 1) RuntimeError("3D Animated Mesh " + File + " not found.");
	tmp = LoadAnimMesh(File, parent);
	if (tmp == 0) RuntimeError("Failed to load 3D Animated Mesh: " + File);
	return eng::Entity(tmp);
}

// don't use in LoadRMesh, as Reg does this manually there. If you wanna fuck around with the logic in that function, be my guest
eng::Texture LoadTexture_Strict(const std::string &File, int flags) {
	int tmp = 0;
	if (FileType(File) != 1) RuntimeError("Texture " + File + " not found.");
	tmp = LoadTexture(File, flags + 256 * int(EnableVRam == 1));
	if (tmp == 0) RuntimeError("Failed to load Texture: " + File);
	return eng::Texture(tmp);
}

eng::Brush LoadBrush_Strict(const std::string &file, int flags, float u, float v) {
	int tmp = 0;
	if (FileType(file) != 1) RuntimeError("Brush Texture " + file + "not found.");
	tmp = LoadBrush(file, flags, u, v);
	if (tmp == 0) RuntimeError("Failed to load Brush: " + file);
	return eng::Brush(tmp);
}

eng::Font LoadFont_Strict(const std::string &file, int height, int bold, int italic, int underline) {
	int tmp = 0;
	if (FileType(file) != 1) RuntimeError("Font " + file + " not found.");
	tmp = LoadFont(file, height, bold, italic, underline);
	if (tmp == 0) RuntimeError("Failed to load Font: " + file);
	return eng::Font(tmp);
}
