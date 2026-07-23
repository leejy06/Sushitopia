#pragma once

#include <vector>

extern const int SCREEN_W;
extern const int SCREEN_H;
extern const int TILE;
extern const int WORLD_W;
extern const int WORLD_H;

enum Block {
    AIR = 0,
    DIRT = 1,
    GRASS = 2,
    BRICK = 3,
    GRASS_DIRT = 4,

    GRASS_SEED = 5,
    TREE = 6
};
extern std::vector<std::vector<int>> world;

bool solid(int id);
void generateWorld();
bool collideRect(float px, float py, int pw, int ph);