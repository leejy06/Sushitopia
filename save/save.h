#pragma once

#include <string>
#include <windows.h>

extern const int MAX_WORLD_NAME_LENGTH;

extern bool worldLoaded;
extern std::string currentWorldName;
extern std::string worldNameInput;

std::string cleanWorldName(const std::string& name);
std::string worldSavePath(const std::string& worldName);

void saveWorld();
bool loadWorld(const std::string& worldName);
void enterWorld();

void drawWorldNameScreen(HDC mem);