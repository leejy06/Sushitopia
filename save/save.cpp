#include "save.h"

#include "../world/world.h"
#include "../drops/drops.h"
#include "../player/player.h"
#include "../inventory/inventory.h"
#include "../graphics/graphics.h"

#include <fstream>
#include <direct.h>

extern bool draggingInventory;

const int MAX_WORLD_NAME_LENGTH = 24;

bool worldLoaded = false;
std::string currentWorldName = "";
std::string worldNameInput = "";

std::string cleanWorldName(const std::string& name)
{
    std::string clean = "";

    for (char c : name)
    {
        if ((c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            c == '_' ||
            c == '-')
        {
            clean += c;
        }
    }

    return clean;
}

std::string worldSavePath(const std::string& worldName)
{
    return "saves\\world\\" + worldName + ".txt";
}

std::string playerSavePath(const std::string& worldName)
{
    return "saves\\player\\" + worldName + ".dat";
}

std::string inventorySavePath(const std::string& worldName)
{
    return "saves\\inventories\\" + worldName + ".dat";
}

std::string settingsSavePath()
{
    return "saves\\settings\\settings.dat";
}

void createSaveFolders()
{
    _mkdir("saves");
    _mkdir("saves\\world");
    _mkdir("saves\\player");
    _mkdir("saves\\inventories");
    _mkdir("saves\\settings");
}

void saveWorld()
{
    if (currentWorldName.empty())
    {
        MessageBoxA(NULL, "No world is currently loaded.", "Save Error", MB_OK);
        return;
    }

    createSaveFolders();

    std::ofstream worldFile(worldSavePath(currentWorldName));

    if (!worldFile)
    {
        MessageBoxA(NULL, "Failed to save world.", "Save Error", MB_OK);
        return;
    }

    worldFile << WORLD_W << " " << WORLD_H << "\n";

    for (int y = 0; y < WORLD_H; y++)
    {
        for (int x = 0; x < WORLD_W; x++)
        {
            worldFile << world[y][x] << " ";
        }

        worldFile << "\n";
    }

    worldFile << drops.size() << "\n";

    for (auto& drop : drops)
    {
        worldFile << drop.x << " "
                << drop.baseY << " "
                << drop.vy << " "
                << drop.blockID << " "
                << drop.quantity << "\n";
    }

    std::ofstream playerFile(playerSavePath(currentWorldName));

    if (playerFile)
    {
        playerFile << player.x << " "
                   << player.y << " "
                   << player.vx << " "
                   << player.vy << "\n";
    }

    std::ofstream inventoryFile(inventorySavePath(currentWorldName));

    if (inventoryFile)
    {
        inventoryFile << inventory.size() << "\n";

        for (auto& item : inventory)
        {
            inventoryFile << item.blockID << " "
                          << item.quantity << "\n";
        }

        inventoryFile << selectedHotbarSlot << "\n";
    }

    std::ofstream settingsFile(settingsSavePath());

    if (settingsFile)
    {
        settingsFile << "last_world " << currentWorldName << "\n";
    }
}

bool loadWorld(const std::string& worldName)
{
    std::ifstream worldFile(worldSavePath(worldName));

    if (!worldFile)
    {
        return false;
    }

    int w, h;
    worldFile >> w >> h;

    if (w != WORLD_W || h != WORLD_H)
    {
        MessageBoxA(NULL, "Save file size does not match world size.", "Load Error", MB_OK);
        return false;
    }

    for (int y = 0; y < WORLD_H; y++)
    {
        for (int x = 0; x < WORLD_W; x++)
        {
            worldFile >> world[y][x];
        }
    }

    drops.clear();

    int dropCount = 0;

    if (worldFile >> dropCount)
    {
        for (int i = 0; i < dropCount; i++)
        {
            DroppedItem drop;

            worldFile >> drop.x
                    >> drop.y
                    >> drop.vy
                    >> drop.blockID
                    >> drop.quantity;

            drop.baseY = drop.y;
            drop.animTime = 0.0f;

            drops.push_back(drop);
        }
    }

    std::ifstream playerFile(playerSavePath(worldName));

    if (playerFile)
    {
        playerFile >> player.x
                   >> player.y
                   >> player.vx
                   >> player.vy;
    }
    else
    {
        player.x = 200;
        player.y = 100;
        player.vx = 0;
        player.vy = 0;
    }

    std::ifstream inventoryFile(inventorySavePath(worldName));

    if (inventoryFile)
    {
        inventory.clear();

        int inventoryCount = 0;
        inventoryFile >> inventoryCount;

        for (int i = 0; i < inventoryCount; i++)
        {
            InventoryItem item;
            inventoryFile >> item.blockID >> item.quantity;
            inventory.push_back(item);
        }

        inventoryFile >> selectedHotbarSlot;

        if (selectedHotbarSlot < 0 ||
            selectedHotbarSlot >= (int)inventory.size())
        {
            selectedHotbarSlot = 0;
        }
    }

    return true;
}

void enterWorld()
{
    std::string cleanName = cleanWorldName(worldNameInput);

    if (cleanName.empty())
    {
        MessageBoxA(NULL, "Please enter a valid world name.", "World Name Error", MB_OK);
        return;
    }

    currentWorldName = cleanName;

    drops.clear();
    inventoryOpen = false;
    draggingInventory = false;

    if (!loadWorld(currentWorldName))
    {
        player.x = 200;
        player.y = 100;
        player.vx = 0;
        player.vy = 0;

        generateWorld();
        saveWorld();
    }

    worldLoaded = true;
    worldNameInput = "";
}

void drawWorldNameScreen(HDC mem)
{
    HBRUSH bg = CreateSolidBrush(RGB(30, 70, 90));
    RECT screen = {0, 0, SCREEN_W, SCREEN_H};

    FillRect(mem, &screen, bg);
    DeleteObject(bg);

    SetBkMode(mem, TRANSPARENT);
    SetTextColor(mem, RGB(255, 255, 255));

    drawText(mem, 330, 150, "Enter World Name");
    drawText(mem, 255, 185, "If the world exists, it will load.");
    drawText(mem, 245, 210, "If it is new, a new world will be created.");

    RECT inputBox = {280, 260, 680, 310};

    HBRUSH inputBrush = CreateSolidBrush(RGB(15, 35, 45));
    FillRect(mem, &inputBox, inputBrush);
    DeleteObject(inputBrush);

    HPEN inputPen = CreatePen(PS_SOLID, 3, RGB(0, 180, 255));
    HGDIOBJ oldPen = SelectObject(mem, inputPen);
    HGDIOBJ oldBrush = SelectObject(mem, GetStockObject(NULL_BRUSH));

    Rectangle(mem, inputBox.left, inputBox.top, inputBox.right, inputBox.bottom);

    SelectObject(mem, oldBrush);
    SelectObject(mem, oldPen);
    DeleteObject(inputPen);

    std::string displayText = worldNameInput;

    if (displayText.empty())
    {
        displayText = "Type world name here...";
        SetTextColor(mem, RGB(180, 180, 180));
    }
    else
    {
        SetTextColor(mem, RGB(255, 255, 255));
    }

    drawText(mem, 300, 277, displayText);

    SetTextColor(mem, RGB(255, 255, 255));
    drawText(mem, 315, 340, "Press ENTER to create/load world");
    drawText(mem, 340, 365, "Allowed: letters, numbers, _ and -");
}