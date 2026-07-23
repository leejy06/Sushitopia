#include "drops.h"

#include "../world/world.h"
#include "../player/player.h"
#include "../graphics/graphics.h"

#include <vector>
#include <string>
#include <cmath>

extern void addToInventory(int blockID, int amount);

std::vector<DroppedItem> drops;

void createDrop(int blockID, float x, float y)
{
    int newTileX = (int)(x / TILE);
    int newTileY = (int)(y / TILE);

    for (auto& drop : drops)
    {
        int dropTileX = (int)(drop.x / TILE);
        int dropTileY = (int)(drop.y / TILE);

        if (drop.blockID == blockID &&
            dropTileX == newTileX &&
            dropTileY == newTileY)
        {
            drop.quantity++;
            return;
        }
    }

        drops.push_back({
            x,
            y,
            0.0f,
            blockID,
            1,
            y,
            0.0f
        });
}

void updateDrops()
{
    for (int i = 0; i < (int)drops.size(); i++)
    {
        // No gravity, drops stay floating where they spawn

        drops[i].animTime += 0.08f;
        drops[i].y = drops[i].baseY + sinf(drops[i].animTime) * 3.0f;
        bool touchingPlayer =
            drops[i].x < player.x + player.w &&
            drops[i].x + 20 > player.x &&
            drops[i].y < player.y + player.h &&
            drops[i].y + 20 > player.y;

        if (touchingPlayer)
        {
            addToInventory(drops[i].blockID, drops[i].quantity);
            drops.erase(drops.begin() + i);
            i--;
        }
    }
}

void drawDrops(HDC mem, int camX, int camY)
{
    HPEN whitePen = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);

    HPEN oldPen = (HPEN)SelectObject(mem, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(mem, nullBrush);

    for (auto& drop : drops)
    {
        int x = (int)drop.x - camX;
        int y = (int)drop.y - camY;

        HBITMAP tex = textureForBlock(drop.blockID);

        if (tex)
        {
            const int itemSize = 18;

            int itemX = x + (20 - itemSize) / 2;
            int itemY = y + (20 - itemSize) / 2;

            Rectangle(
                mem,
                itemX - 1,
                itemY - 1,
                itemX + itemSize + 1,
                itemY + itemSize + 1
            );

            drawBitmap(mem, tex, itemX, itemY, itemSize, itemSize);
        }

        if (drop.quantity > 1)
        {
            SetBkMode(mem, TRANSPARENT);
            SetTextColor(mem, RGB(255, 255, 255));

            std::string qty = std::to_string(drop.quantity);
            drawText(mem, x + 11, y + 7, qty);
        }
    }

    SelectObject(mem, oldPen);
    SelectObject(mem, oldBrush);
    DeleteObject(whitePen);
}