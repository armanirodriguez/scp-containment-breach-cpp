#pragma once

eng::Image LoadImage_Strict(const std::string &file);
eng::Entity LoadMesh_Strict(const std::string &File, eng::Entity parent = {});
eng::Entity LoadAnimMesh_Strict(const std::string &File, eng::Entity parent = {});
eng::Texture LoadTexture_Strict(const std::string &File, int flags = 1);
eng::Brush LoadBrush_Strict(const std::string &file, int flags, float u = 1.0f, float v = 1.0f);
eng::Font LoadFont_Strict(const std::string &file = "Tahoma", int height = 13, int bold = 0, int italic = 0, int underline = 0);
