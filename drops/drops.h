#pragma once

#include <vector>
#include <windows.h>

struct DroppedItem {
    float x;
    float y;
    float vy;
    int blockID;
    int quantity;

    float baseY;
    float animTime;
};
extern std::vector<DroppedItem> drops;

void createDrop(int blockID, float x, float y);
void updateDrops();
void drawDrops(HDC mem, int camX, int camY);