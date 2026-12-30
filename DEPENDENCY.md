# Reorite Engine Dependencies

This document lists the libraries and tools required to build and work on Reorite Engine.

## Core Dependencies

### SDL2

**Purpose:** Window creation, event/input handling and rendering.

### SDL2_image

**Purpose:** Image loading.

### SDL2_ttf

**Purpose:** Font loading and text rendering.

### SDL2_mixer

**Purpose:** Music & SFX Loading & Play.

### nlohmann/json

**Purpose:** JSON configuration save/load.

The project uses `nlohmann/json` in its configuration system. Check the repository's source and bundled headers for the exact integration.

### FFmpeg(internally & Already Included)

**Purpose:** Splash Screen uses FFmpeg to show Intro Screen

The project uses FFmpeg for Splash Screen Advance User can also use it to make a Video Player System :)

## Build Requirements

- C++17 or newer.
- A compatible C++ compiler:
  - GCC: 16.2.0
  - Clang: Not Verified(nor Tested)
  - MSVC: Not Verified(nor Tested)
- SDL2 development files.
- SDL2_image development files.
- SDL2_ttf development files.
- SDL2_mixer development files.

### Current development environment

- Windows
- MSYS2 UCRT64
- GCC / g++

Example package installation in the MSYS2 UCRT64 terminal:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_image mingw-w64-ucrt-x86_64-SDL2_ttf mingw-w64-ucrt-x86_64-SDL2_mixer
```

Package availability and names may change; consult the MSYS2 package repository if the command no longer matches your environment.

## Example Compilation Command

For a Windows MSYS2 UCRT64 build using image and font features:

```bash
g++ main.cpp -o Reorite.exe -std=c++17 -mconsole -I . -lmingw32 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lSDL2
```

This is an example for the current development environment. Other platforms and toolchains may require different compiler and linker flags.

## Platform Support Status

| Platform | Status |
|---|---|
| Windows | Current development environment |
| Linux | Planned / not yet verified |
| macOS | Planned / not yet verified |

Reorite has moved away from a Windows-specific message-box API and uses SDL's message-box API. This is a portability improvement, but the complete engine has not yet been confirmed to build and run on Linux or macOS.

## Build System

- CMake: completed.
- Current documented build example: manual compiler invocation using MSYS2 UCRT64(If this dosen't work don't panik use CMake instead(It's verified by the [Creator](https://guns.lol/pskingxd))).

A cross-platform build configuration should be added and tested before claiming consistent build support across operating systems.
