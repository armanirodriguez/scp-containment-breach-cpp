#pragma once

int LoadImage_Strict(const std::string &file);
int LoadMesh_Strict(const std::string &File, int parent = 0);
int LoadAnimMesh_Strict(const std::string &File, int parent = 0);
int LoadTexture_Strict(const std::string &File, int flags = 1);
int LoadBrush_Strict(const std::string &file, int flags, float u = 1.0f, float v = 1.0f);
int LoadFont_Strict(const std::string &file = "Tahoma", int height = 13, int bold = 0, int italic = 0, int underline = 0);
