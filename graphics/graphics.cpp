#include "graphics.h"
#include "../world/world.h"
HBITMAP dirtTex = NULL;
HBITMAP grassTex = NULL;
HBITMAP brickTex = NULL;
HBITMAP grassDirtTex = NULL;
HBITMAP playerRightTex = NULL;
HBITMAP playerLeftTex = NULL;

HBITMAP loadBitmapFile(const char* path) {
    return (HBITMAP)LoadImageA(NULL, path, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
}

void drawBitmap(HDC target, HBITMAP bitmap, int x, int y, int w, int h)

{
    if (!bitmap) return;

    BITMAP bmpInfo;
    GetObject(bitmap, sizeof(BITMAP), &bmpInfo);

    HDC bitmapDC = CreateCompatibleDC(target);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(bitmapDC, bitmap);

    StretchBlt(
        target,
        x,
        y,
        w,
        h,
        bitmapDC,
        0,
        0,
        bmpInfo.bmWidth,
        bmpInfo.bmHeight,
        SRCCOPY
    );

    SelectObject(bitmapDC, oldBitmap);
    DeleteDC(bitmapDC);
}
HBITMAP textureForBlock(int id) {
    switch (id) {
    case DIRT: return dirtTex;
    case GRASS: return grassTex;
    case BRICK: return brickTex;
    case GRASS_DIRT: return grassDirtTex;
    default: return NULL;
    }
}

void loadTextures() {
    dirtTex = loadBitmapFile("textures\\blocks\\dirt.bmp");
    grassTex = loadBitmapFile("textures\\blocks\\grass.bmp");
    brickTex = loadBitmapFile("textures\\blocks\\brick.bmp");
    grassDirtTex = loadBitmapFile("textures\\blocks\\grass_dirt.bmp");
    playerRightTex = loadBitmapFile("textures\\player\\player_right.bmp");
    playerLeftTex = loadBitmapFile("textures\\player\\player_left.bmp");

    if (!dirtTex) MessageBoxA(NULL, "Failed to load textures\\blocks\\dirt.bmp", "Texture Error", MB_OK);
    if (!grassTex) MessageBoxA(NULL, "Failed to load textures\\blocks\\grass.bmp", "Texture Error", MB_OK);
    if (!brickTex) MessageBoxA(NULL, "Failed to load textures\\blocks\\brick.bmp", "Texture Error", MB_OK);
    if (!grassDirtTex) MessageBoxA(NULL, "Failed to load textures\\blocks\\grass_dirt.bmp", "Texture Error", MB_OK);
    if (!playerRightTex) MessageBoxA(NULL, "Failed to load textures\\player\\player_right.bmp", "Texture Error", MB_OK);
    if (!playerLeftTex) MessageBoxA(NULL, "Failed to load textures\\player\\player_left.bmp", "Texture Error", MB_OK);
}

void deleteTextures() {
    if (dirtTex) DeleteObject(dirtTex);
    if (grassTex) DeleteObject(grassTex);
    if (brickTex) DeleteObject(brickTex);
    if (grassDirtTex) DeleteObject(grassDirtTex);
    if (playerRightTex) DeleteObject(playerRightTex);
    if (playerLeftTex) DeleteObject(playerLeftTex);
}