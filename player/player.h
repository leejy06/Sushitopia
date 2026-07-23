#pragma once

struct Player {
    float x = 200;
    float y = 100;
    float vx = 0;
    float vy = 0;
    int w = 32;
    int h = 32;
    bool onGround = false;
};

extern Player player;
extern bool facingLeft;

void updatePlayer();
void getCamera(int& camX, int& camY);