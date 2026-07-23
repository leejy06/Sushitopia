## Sushitopia - Growtopia inspired 2D Game
A childhood game I loved and I recreated it from scratch!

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
g++ -mwindows -lgdi32 -o Sushitopia.exe main.cpp world\*.cpp player\*.cpp drops\*.cpp inventory\*.cpp graphics\*.cpp save\*.cpp
```

Then run:

```bat
Sushitopia.exe
```


