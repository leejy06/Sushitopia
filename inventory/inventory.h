#pragma once
#include <vector>
#include <windows.h>

extern const RECT INVENTORY_PANEL;
extern const RECT INVENTORY_CLOSE_BUTTON;
struct InventoryItem {
    int blockID;
    int quantity;
};

extern std::vector<InventoryItem> inventory;
extern int selectedHotbarSlot;
extern bool inventoryOpen;

void addToInventory(int blockID, int amount);
bool removeFromInventory(int blockID, int amount);
int getSelectedBlock();

void drawInventory(HDC mem);
void drawHotbar(HDC mem);

bool handleInventoryClick(int mouseX, int mouseY);
bool handleHotbarClick(int mouseX, int mouseY);
bool mouseOnHotbar(int mouseY);
bool pointInRect(int x, int y, const RECT& r);
