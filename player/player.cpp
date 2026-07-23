#include "player.h"
#include "../world/world.h"
#include <algorithm>
#include <windows.h>

extern bool keys[256];

Player player;
bool facingLeft = false;


void getCamera(int& camX, int& camY) {
    camX = (int)(player.x + player.w / 2 - SCREEN_W / 2);
    camY = (int)(player.y + player.h / 2 - SCREEN_H / 2);

    camX = std::clamp(camX, 0, WORLD_W * TILE - SCREEN_W);
    camY = std::clamp(camY, 0, WORLD_H * TILE - SCREEN_H);
}

void updatePlayer() {
    const float moveSpeed = 0.55f;
    const float maxSpeed = 5.0f;
    const float gravity = 0.45f;
    const float friction = 0.82f;

    bool left = keys['A'] || keys[VK_LEFT];
    bool right = keys['D'] || keys[VK_RIGHT];
    bool jump = keys['W'] || keys[VK_UP] || keys[VK_SPACE];

    if (left) {
        player.vx -= moveSpeed;
        facingLeft = true;
    }

    if (right) {
        player.vx += moveSpeed;
        facingLeft = false;
    }

    player.vx = std::clamp(player.vx, -maxSpeed, maxSpeed);

    if (!left && !right) {
        player.vx *= friction;
    }

    if (jump && player.onGround) {
        player.vy = -10.5f;
        player.onGround = false;
    }

    player.vy += gravity;
    player.vy = std::min(player.vy, 12.0f);

    float nextX = player.x + player.vx;

    if (!collideRect(nextX, player.y, player.w, player.h)) {
        player.x = nextX;
    } else {
        int step = (player.vx > 0) ? 1 : -1;

        while (!collideRect(player.x + step, player.y, player.w, player.h)) {
            player.x += step;
        }

        player.vx = 0;
    }

    float nextY = player.y + player.vy;
    player.onGround = false;

    if (!collideRect(player.x, nextY, player.w, player.h)) {
        player.y = nextY;
    } else {
        if (player.vy > 0) {
            player.onGround = true;
        }

        int step = (player.vy > 0) ? 1 : -1;

        while (!collideRect(player.x, player.y + step, player.w, player.h)) {
            player.y += step;
        }

        player.vy = 0;
    }
}
