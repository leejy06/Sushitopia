#pragma once
#include <windows.h>
#include <string>

extern HBITMAP dirtTex;
extern HBITMAP grassTex;
extern HBITMAP brickTex;
extern HBITMAP grassDirtTex;
extern HBITMAP playerRightTex;
extern HBITMAP playerLeftTex;

void drawText(HDC hdc, int x, int y, const std::string& text);
HBITMAP textureForBlock(int id);
void loadTextures();
void deleteTextures();
void drawBitmap(HDC target, HBITMAP bitmap, int x, int y, int w, int h);