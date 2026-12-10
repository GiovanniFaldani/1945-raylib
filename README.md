# 1945-raylib
Partial remake of 1945 by Mark Overmars, Ari Feldman and Dung Truong done using C with Raylib

## How to play
Move with either WASD or the arrow keys.

Shoot with space.

Exit the game with ESC.

## Build from source
The repository comes with the Windows x64 distribution of raylib, so on Windows just run

```PowerShell
cmake -B .\build\
cmake --build .\build\ --config Release
```

from the project root, and the binary will be found at the following path `build/Release/1945.exe`