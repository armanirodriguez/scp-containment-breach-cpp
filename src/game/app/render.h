#pragma once

// ---- fullscreen_window_fix.bb
constexpr int C_GWL_STYLE = -16;
constexpr int C_WS_POPUP = (-2147483647 - 1);
constexpr int C_HWND_TOP = 0;
constexpr int C_SWP_SHOWWINDOW = 64;

// ======== globals and Dim arrays
extern int G_desktop_screen_width;
extern int G_desktop_screen_height;
extern int G_viewport_x;
extern int G_viewport_y;
extern int G_viewport_width;
extern int G_viewport_height;
extern int G_app_handle;
extern int ark_blur_image;
extern int ark_blur_texture;
extern int ark_sw;
extern int ark_sh;
extern int ark_blur_cam;

void GetDesktopSize();
void SyncGame();
void bbInclude_fullscreen_window_fix();
void CreateBlurImage();
void UpdateBlur(float power);
int Graphics3DExt(int width, int height, int depth = 32, int mode = 2);
int ResizeImage2(int image, int width, int height);
void RenderWorld2();
void ScaleRender(float x, float y, float hscale = 1.0f, float vscale = 1.0f);
void InitFastResize();
int Create3DIcon(int width, int height, std::string modelpath, float modelX = 0.0f, float modelY = 0.0f, float modelZ = 0.0f, float modelPitch = 0.0f, float modelYaw = 0.0f, float modelRoll = 0.0f, float modelscaleX = 1.0f, float modelscaleY = 1.0f, float modelscaleZ = 1.0f, int withfog = 0);
