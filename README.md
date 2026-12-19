
# [Past lifr]

A text based horror game for the Windows console, written in C++.

A paranormal investigator arrives at a house with a terrifying reputation. Room by room, he uncovers the story of the woman who died there, and the house has secrets of its own. How it ends depends on what you choose to do.

## Features

- ASCII-art map for every room
- Story told room by room through short notes
- Background music with a separate track for the final scene
- Multiple endings

## Controls

The controls for each room are printed under its map.

| Key | Action |
|---|---|
like:
| `E` | Interact, inspect or pick up |
| `F` | Special action (shown on the map when available) |
| `C` | Use the thermal camera (Parlor) |
| `Q` | Quit |
Everything is mentioned when you play the game to progress it.

## Requirements

- Windows (the game uses `conio.h` and the Windows audio library)
- [Dev-C++](https://github.com/Embarcadero/Dev-Cpp) with TDM-GCC 9.2.0 or newer
- C++11 or later (`-std=c++17` recommended)

## How to build and run

1. Clone or download this repository.
2. Open `GAME.dev` in Dev-C++.
3. Go to **Project > Project Options > Parameters**, and under **Linker** add:
   ```
   -lwinmm
   ```
4. Go to **Tools > Compiler Options > General**, tick *Add the following commands when calling the compiler*, and add:
   ```
   -std=c++17
   ```
5. Press **F11** (Compile & Run).

Run the game from inside Dev-C++, or keep the `assets` folder in the same directory as the `.exe`. Music and story files are loaded from `assets/`, so the game will not find them otherwise.

## Project structure

```
GAMEFORME/
├── main.cpp          Game loop, controls and progression
├── maps.cpp / .h     ASCII maps for each room
├── story.cpp / .h    Loads and displays the story notes
├── audio.cpp / .h    Background music (Windows MCI)
├── GAME.dev     Dev-C++ project file
soundtrack.mp3, fire.mp3 (individually avaliable in this repository)
One text file per room (Story for .txt)
```

## Troubleshooting

- **`undefined reference to mciSendStringA`**: add `-lwinmm` under Project Options > Parameters > Linker.
- **No music**: check that the files are named exactly `soundtrack.mp3` and `fire.mp3` and sit in `assets/audio`. Turn on file extensions in Explorer to make sure there is no hidden `.mp3.mp3`.
- **`Error opening file` on a story screen**: the `assets/story` folder is missing or the game is running from a different folder.

