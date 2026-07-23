

#include <windows.h>
#include <algorithm>
#include <string>
#include <direct.h>

#include "graphics/graphics.h"
#include "world/world.h"
#include "player/player.h"
#include "drops/drops.h"
#include "inventory/inventory.h"
#include "save/save.h"

const int SCREEN_W = 960;
const int SCREEN_H = 540;
const int TILE = 32;
const int WORLD_W = 120;
const int WORLD_H = 45;

bool keys[256]{};
bool inventoryOpen = false;
bool draggingInventory = false;
int dragStartY = 0;

HWND g_hwnd = NULL;

void drawText(HDC hdc, int x, int y, const std::string& text)
{
    TextOutA(hdc, x, y, text.c_str(), (int)text.size());
}

void mouseBlockAction(bool place)
{
    if (inventoryOpen) return;

    POINT p;
    GetCursorPos(&p);
    ScreenToClient(g_hwnd, &p);

    int camX, camY;
    getCamera(camX, camY);

    int tx = (p.x + camX) / TILE;
    int ty = (p.y + camY) / TILE;

    if (tx < 0 || tx >= WORLD_W || ty < 0 || ty >= WORLD_H) return;

    if (!place)
    {
        int brokenBlock = world[ty][tx];

        if (brokenBlock != AIR)
        {
            world[ty][tx] = AIR;

            createDrop(
                brokenBlock,
                (float)(tx * TILE),
                (float)(ty * TILE)
            );
        }

        return;
    }

    if (world[ty][tx] != AIR) return;

    float blockX = tx * TILE;
    float blockY = ty * TILE;

    bool insidePlayer =
        !(player.x + player.w <= blockX ||
          player.x >= blockX + TILE ||
          player.y + player.h <= blockY ||
          player.y >= blockY + TILE);

    if (insidePlayer) return;

    int blockToPlace = getSelectedBlock();

    if (removeFromInventory(blockToPlace, 1))
    {
        if (removeFromInventory(blockToPlace, 1))
        {
            world[ty][tx] = blockToPlace;
        }
    }
}

void drawBlockBorder(HDC hdc, const RECT& r)
{
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(70, 70, 70));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Rectangle(hdc, r.left, r.top, r.right, r.bottom);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void render(HDC hdc)
{
    static HDC mem = NULL;
    static HBITMAP backBuffer = NULL;

    if (mem == NULL)
    {
        mem = CreateCompatibleDC(hdc);
        backBuffer = CreateCompatibleBitmap(hdc, SCREEN_W, SCREEN_H);
        SelectObject(mem, backBuffer);
    }

    HBRUSH sky = CreateSolidBrush(RGB(135, 206, 235));
    RECT screen = {0, 0, SCREEN_W, SCREEN_H};
    FillRect(mem, &screen, sky);
    DeleteObject(sky);

    if (!worldLoaded)
    {
        drawWorldNameScreen(mem);
        BitBlt(hdc, 0, 0, SCREEN_W, SCREEN_H, mem, 0, 0, SRCCOPY);
        return;
    }

    int camX, camY;
    getCamera(camX, camY);

    int startX = camX / TILE;
    int endX = std::min(WORLD_W, (camX + SCREEN_W) / TILE + 2);
    int startY = camY / TILE;
    int endY = std::min(WORLD_H, (camY + SCREEN_H) / TILE + 2);

    for (int y = startY; y < endY; y++)
    {
        for (int x = startX; x < endX; x++)
        {
            int id = world[y][x];

            if (id == AIR) continue;

            int drawX = x * TILE - camX;
            int drawY = y * TILE - camY;

            drawBitmap(mem, textureForBlock(id), drawX, drawY, TILE, TILE);

            RECT r = { drawX, drawY, drawX + TILE, drawY + TILE };
            drawBlockBorder(mem, r);
        }
    }

    drawDrops(mem, camX, camY);

    HBITMAP playerTex = facingLeft ? playerLeftTex : playerRightTex;

    drawBitmap(
        mem,
        playerTex,
        (int)player.x - camX,
        (int)player.y - camY,
        player.w,
        player.h
    );

    SetBkMode(mem, TRANSPARENT);
    SetTextColor(mem, RGB(0, 0, 0));

    drawText(
        mem,
        10,
        10,
        "World: " + currentWorldName + "   A/D move, Space jump, K save, I inventory"
    );

    drawText(
        mem,
        10,
        30,
        "Selected block: " + std::to_string(getSelectedBlock()) +
        "   Press 1-9 to select hotbar slots"
    );

    drawHotbar(mem);
    drawInventory(mem);

    BitBlt(hdc, 0, 0, SCREEN_W, SCREEN_H, mem, 0, 0, SRCCOPY);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_KEYDOWN:
        if (!worldLoaded)
        {
            if (wParam == VK_RETURN)
            {
                enterWorld();
            }

            return 0;
        }

        keys[wParam] = true;

        if (wParam == VK_ESCAPE)
        {
            saveWorld();

            worldLoaded = false;
            currentWorldName = "";
            worldNameInput = "";
            inventoryOpen = false;
            draggingInventory = false;

            player.x = 200;
            player.y = 100;
            player.vx = 0;
            player.vy = 0;

            return 0;
        }

        if (wParam == 'I')
        {
            inventoryOpen = !inventoryOpen;
        }

        if (wParam == 'K')
        {
            saveWorld();
        }

        if (wParam >= '1' && wParam <= '9')
        {
            int slot = wParam - '1';

            if (slot < (int)inventory.size())
            {
                selectedHotbarSlot = slot;
            }
        }

        return 0;

    case WM_CHAR:
        if (!worldLoaded)
        {
            if (wParam == VK_BACK)
            {
                if (!worldNameInput.empty())
                {
                    worldNameInput.pop_back();
                }

                return 0;
            }

            if (wParam == VK_RETURN)
            {
                enterWorld();
                return 0;
            }

            if (worldNameInput.length() < MAX_WORLD_NAME_LENGTH)
            {
                char c = (char)wParam;

                if ((c >= 'A' && c <= 'Z') ||
                    (c >= 'a' && c <= 'z') ||
                    (c >= '0' && c <= '9') ||
                    c == '_' ||
                    c == '-')
                {
                    worldNameInput += c;
                }
            }

            return 0;
        }

        return 0;

    case WM_KEYUP:
        keys[wParam] = false;
        return 0;

    case WM_LBUTTONDOWN:
    {
        if (!worldLoaded) return 0;

        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);

        if (inventoryOpen)
        {
            if (pointInRect(mouseX, mouseY, INVENTORY_CLOSE_BUTTON))
            {
                inventoryOpen = false;
                return 0;
            }

            if (handleInventoryClick(mouseX, mouseY))
            {
                return 0;
            }

            return 0;
        }

        if (mouseOnHotbar(mouseY))
        {
            if (handleHotbarClick(mouseX, mouseY))
            {
                return 0;
            }

            draggingInventory = true;
            dragStartY = mouseY;
            return 0;
        }

        mouseBlockAction(false);
        return 0;
    }

    case WM_MOUSEMOVE:
        if (!worldLoaded) return 0;

        if (draggingInventory)
        {
            int mouseY = HIWORD(lParam);

            if (dragStartY - mouseY > 40)
            {
                inventoryOpen = true;
                draggingInventory = false;
            }
        }

        return 0;

    case WM_LBUTTONUP:
        draggingInventory = false;
        return 0;

    case WM_RBUTTONDOWN:
        if (!worldLoaded) return 0;

        mouseBlockAction(true);
        return 0;

    case WM_DESTROY:
        deleteTextures();
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    _mkdir("saves");
    _mkdir("saves\\world");

    loadTextures();

    const char CLASS_NAME[] = "GrowtopiaStyleSandbox";

    WNDCLASSA wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    RECT windowRect = {0, 0, SCREEN_W, SCREEN_H};

    AdjustWindowRect(
        &windowRect,
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        FALSE
    );

    g_hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Growtopia Style 2D Sandbox - C++",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!g_hwnd) return 0;

    ShowWindow(g_hwnd, nCmdShow);

    MSG msg{};
    LARGE_INTEGER freq, last, now;

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);

    double accumulator = 0.0;
    const double dt = 1.0 / 60.0;

    while (true)
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                return 0;
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        QueryPerformanceCounter(&now);

        double elapsed =
            (double)(now.QuadPart - last.QuadPart) / freq.QuadPart;

        last = now;
        accumulator += elapsed;

        while (accumulator >= dt)
        {
            if (worldLoaded)
            {
                updatePlayer();
                updateDrops();
            }

            accumulator -= dt;
        }

        HDC hdc = GetDC(g_hwnd);
        render(hdc);
        ReleaseDC(g_hwnd, hdc);

        static int fps = 0;
        static DWORD lastFpsTime = GetTickCount();

        fps++;

        if (GetTickCount() - lastFpsTime >= 1000)
        {
            char title[128];
            sprintf(title, "Growtopia Starter - FPS: %d", fps);
            SetWindowTextA(g_hwnd, title);

            fps = 0;
            lastFpsTime = GetTickCount();
        }
        Sleep(1);
    }

    return 0;
}
