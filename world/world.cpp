#include "world.h"
#include <cmath>

std::vector<std::vector<int>> world(WORLD_H, std::vector<int>(WORLD_W, AIR));

bool solid(int id) {
    return id != AIR;
}

void generateWorld() {
    for (int x = 0; x < WORLD_W; x++) {
        int ground = 24 + (int)(std::sin(x * 0.15) * 3);

        for (int y = ground; y < WORLD_H; y++) {
            world[y][x] = (y == ground) ? GRASS_DIRT : DIRT;
        }
    }

    for (int x = 15; x < 22; x++) world[18][x] = BRICK;
    for (int x = 35; x < 43; x++) world[15][x] = BRICK;
    for (int y = 20; y < 24; y++) world[y][50] = BRICK;
}

bool collideRect(float px, float py, int pw, int ph) {
    int left = (int)std::floor(px / TILE);
    int right = (int)std::floor((px + pw - 1) / TILE);
    int top = (int)std::floor(py / TILE);
    int bottom = (int)std::floor((py + ph - 1) / TILE);

    for (int y = top; y <= bottom; y++) {
        for (int x = left; x <= right; x++) {
            if (x < 0 || x >= WORLD_W || y < 0 || y >= WORLD_H) return true;
            if (solid(world[y][x])) return true;
        }
    }

    return false;
}