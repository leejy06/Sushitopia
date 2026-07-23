#include "inventory.h"
#include "../world/world.h"
#include "../graphics/graphics.h"
#include <string>


const RECT INVENTORY_PANEL = {80, 60, 880, 500};
const RECT INVENTORY_CLOSE_BUTTON = {830, 75, 865, 110};


bool pointInRect(int x, int y, const RECT& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}



std::vector<InventoryItem> inventory = {
    {DIRT, 50},
    {GRASS, 25},
    {BRICK, 10},
};

int selectedHotbarSlot = 0;

extern const RECT INVENTORY_PANEL;
extern const RECT INVENTORY_CLOSE_BUTTON;

void addToInventory(int blockID, int amount) {
    if (blockID == AIR) return;

    for (auto& item : inventory) {
        if (item.blockID == blockID) {
            item.quantity += amount;
            return;
        }
    }

    inventory.push_back({blockID, amount});
}

bool removeFromInventory(int blockID, int amount) {
    for (auto& item : inventory) {
        if (item.blockID == blockID && item.quantity >= amount) {
            item.quantity -= amount;
            return true;
        }
    }

    return false;
}

int getSelectedBlock()
{
    if (selectedHotbarSlot >= 0 &&
        selectedHotbarSlot < (int)inventory.size())
    {
        return inventory[selectedHotbarSlot].blockID;
    }

    return DIRT;
}

void drawInventory(HDC mem) {
    if (!inventoryOpen) return;

    HBRUSH panelBrush = CreateSolidBrush(RGB(25, 55, 70));
    FillRect(mem, &INVENTORY_PANEL, panelBrush);
    DeleteObject(panelBrush);

    HPEN panelPen = CreatePen(PS_SOLID, 4, RGB(0, 180, 255));
    HGDIOBJ oldPen = SelectObject(mem, panelPen);
    HGDIOBJ oldBrush = SelectObject(mem, GetStockObject(NULL_BRUSH));

    Rectangle(
        mem,
        INVENTORY_PANEL.left,
        INVENTORY_PANEL.top,
        INVENTORY_PANEL.right,
        INVENTORY_PANEL.bottom
    );

    SelectObject(mem, oldBrush);
    SelectObject(mem, oldPen);
    DeleteObject(panelPen);

    SetBkMode(mem, TRANSPARENT);
    SetTextColor(mem, RGB(255, 255, 255));

    drawText(mem, 110, 85, "Inventory");

    // Close button
    HBRUSH closeBrush = CreateSolidBrush(RGB(190, 45, 45));
    FillRect(mem, &INVENTORY_CLOSE_BUTTON, closeBrush);
    DeleteObject(closeBrush);

    HPEN closePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HGDIOBJ oldClosePen = SelectObject(mem, closePen);
    HGDIOBJ oldCloseBrush = SelectObject(mem, GetStockObject(NULL_BRUSH));

    Rectangle(
        mem,
        INVENTORY_CLOSE_BUTTON.left,
        INVENTORY_CLOSE_BUTTON.top,
        INVENTORY_CLOSE_BUTTON.right,
        INVENTORY_CLOSE_BUTTON.bottom
    );

    SelectObject(mem, oldCloseBrush);
    SelectObject(mem, oldClosePen);
    DeleteObject(closePen);

    drawText(mem, 843, 83, "X");

    // Search bar
    RECT searchBar = {110, 130, 850, 165};

    HBRUSH searchBrush = CreateSolidBrush(RGB(15, 35, 45));
    FillRect(mem, &searchBar, searchBrush);
    DeleteObject(searchBrush);

    Rectangle(mem, searchBar.left, searchBar.top, searchBar.right, searchBar.bottom);
    drawText(mem, 125, 139, "Enter Item Name");

    const int cols = 10;
    const int slotSize = 68;
    const int slotW = 58;
    const int startX = 110;
    const int startY = 200;

    for (int i = 0; i < 40; i++) {
        int row = i / cols;
        int col = i % cols;

        int x = startX + col * slotSize;
        int y = startY + row * slotSize;

        RECT slot = {x, y, x + slotW, y + slotW};

        HBRUSH slotBrush = CreateSolidBrush(RGB(20, 45, 55));
        FillRect(mem, &slot, slotBrush);
        DeleteObject(slotBrush);

        HPEN slotPen = CreatePen(PS_SOLID, 3, RGB(150, 180, 185));
        HGDIOBJ oldSlotPen = SelectObject(mem, slotPen);
        HGDIOBJ oldSlotBrush = SelectObject(mem, GetStockObject(NULL_BRUSH));

        Rectangle(mem, slot.left, slot.top, slot.right, slot.bottom);

        SelectObject(mem, oldSlotBrush);
        SelectObject(mem, oldSlotPen);
        DeleteObject(slotPen);

        if (i >= (int)inventory.size()) continue;

        InventoryItem& item = inventory[i];
        drawBitmap(
                    mem,
                    textureForBlock(item.blockID),
                    x + 9,
                    y + 6,
                    40,
                    40
                );
        std::string qty = std::to_string(item.quantity);

        SetTextColor(mem, RGB(255, 255, 255));
        drawText(mem, x + 33, y + 36, qty);
    }
}

void drawHotbar(HDC mem) {
    const int slotSize = 58;
    const int gap = 8;
    const int totalSlots = 5;

    int startX = (SCREEN_W / 2) - ((slotSize + gap) * totalSlots / 2);
    int y = SCREEN_H - 75;

    for (int i = 0; i < totalSlots; i++) {
        int x = startX + i * (slotSize + gap);

        RECT slot = {x, y, x + slotSize, y + slotSize};

        HBRUSH slotBrush = CreateSolidBrush(RGB(40, 90, 105));
        FillRect(mem, &slot, slotBrush);
        DeleteObject(slotBrush);

        bool selected = (i == selectedHotbarSlot);
        HPEN borderPen = CreatePen(
            PS_SOLID,
            selected ? 5 : 3,
            selected ? RGB(255, 220, 0) : RGB(120, 220, 240)
        );

        HGDIOBJ oldPen = SelectObject(mem, borderPen);
        HGDIOBJ oldBrush = SelectObject(mem, GetStockObject(NULL_BRUSH));

        Rectangle(mem, slot.left, slot.top, slot.right, slot.bottom);

        SelectObject(mem, oldBrush);
        SelectObject(mem, oldPen);
        DeleteObject(borderPen);

        if (i >= (int)inventory.size()) continue;

        InventoryItem& item = inventory[i];
        drawBitmap(
            mem,
            textureForBlock(item.blockID),
            x + 9,
            y + 6,
            40,
            40
        );

    

        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(255, 255, 255));

        std::string qty = std::to_string(item.quantity);
        drawText(mem, x + 34, y + 34, qty);
    }
}

bool handleInventoryClick(int mouseX, int mouseY)
{
    const int cols = 10;
    const int slotSize = 68;
    const int slotW = 58;
    const int startX = 110;
    const int startY = 200;

    for (int i = 0; i < (int)inventory.size(); i++)
    {
        int row = i / cols;
        int col = i % cols;

        int x = startX + col * slotSize;
        int y = startY + row * slotSize;

        RECT slot = {x, y, x + slotW, y + slotW};

        if (pointInRect(mouseX, mouseY, slot))
        {
            selectedHotbarSlot = i;
            inventoryOpen = false;
            return true;
        }
    }

    return false;
}

bool handleHotbarClick(int mouseX, int mouseY)
{
    const int slotSize = 58;
    const int gap = 8;
    const int totalSlots = 5;

    int startX = (SCREEN_W / 2) - ((slotSize + gap) * totalSlots / 2);
    int y = SCREEN_H - 75;

    for (int i = 0; i < totalSlots; i++)
    {
        int x = startX + i * (slotSize + gap);
        RECT slot = {x, y, x + slotSize, y + slotSize};

        if (pointInRect(mouseX, mouseY, slot))
        {
            if (i < (int)inventory.size())
            {
                selectedHotbarSlot = i;
            }

            return true;
        }
    }

    return false;
}

bool mouseOnHotbar(int mouseY) {
    return mouseY >= SCREEN_H - 90;
}