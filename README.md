
# Growtopia-style 2D Sandbox Starter in C++



## Features
- 2D tile world
- Player movement
- Jumping and gravity
- Block collision
- Break blocks
- Place blocks
- Camera follows player
- No external game engine required

## Controls
- A / D or Left / Right = Move
- Space / W / Up = Jump
- Left click = Break block
- Right click = Place block
- 1 = Dirt
- 2 = Grass
- 3 = Brick
- Esc = Quit

## Compile to .exe using MinGW g++

Install MinGW-w64, then open CMD in this folder and run:

```bat
g++ main.cpp -o Sushitopia.exe -mwindows -lgdi32 -luser32
```

Then run:

```bat
Sushitopia.exe
```

## Compile using Visual Studio Developer Command Prompt

```bat
cl main.cpp user32.lib gdi32.lib /Fe:GrowtopiaStarter.exe
```

## Notes
This is a starter project, not a full Growtopia clone.
You can add:
- Multiplayer
- Inventory
- Saving/loading world
- Login system
- More blocks
- Enemies
- Item drops
