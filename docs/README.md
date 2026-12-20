# Reorite Engine Documentation

**Reorite Engine** is an open-source, code-first Visual Novel Engine project inspired by Ren'Py, built using C++ and SDL2.

> **Development Status:** Under Development  

Reorite focuses on providing a simple, code-oriented API for creating visual novels and 2D applications.

## Contents

1. Overview
2. Requirements
3. Project Structure
4. Getting Started
5. Initialization
6. Window Configuration
7. System Configuration
8. Background and Drawing Colors
9. Drawing API
10. Configuration Save & Load
11. Application Loop
12. About and License
13. Image Loading
14. Current Limitations

---

## 1. Overview

Reorite is a C++-based Visual Novel Engine project that uses SDL2 for window management and rendering.

The engine provides a simplified API through a single header:

```cpp
#include "Reorite.h"
```

All engine APIs are available inside the `Reorite` namespace.

### Main Features

- SDL2-based rendering.
- Configurable window dimensions and title.
- GPU-accelerated or software rendering selection.
- VSync configuration.
- Basic 2D drawing primitives.
- JSON-based configuration saving and loading.
- PNG image loading through SDL2_image.

## 2. Requirements

- C++17 compatible compiler.
- SDL2 development library.
- SDL2_image development library.
- Windows operating system (the current helper implementation uses Windows API).
- MSYS2 UCRT64 is recommended for the current development setup.

Reorite also bundles `nlohmann/json` for JSON configuration handling.

### Compilation

Example using MSYS2 UCRT64:

```bash
g++ main.cpp -o Reorite.exe -std=c++17 -mconsole -I . -lmingw32 -lSDL2_image -lSDL2
```

Make sure SDL2 and SDL2_image are installed and their library paths are configured correctly.

## 3. Project Structure

```text
ReoriteEngine/
│
├── Reorite.h
├── main.cpp
│
├── src/
│   ├── helper.hpp
│   └── window.hpp
│
├── lib/
│   ├── drawing.hpp
│   ├── initializer.hpp
│   ├── saveload.hpp
│   ├── loadimage.hpp
│   └── json.hpp
│
├── docs/
│   ├── README.md
│   ├── IMAGE_LOADING.md
│   └── reorite-engine-logo.png
│
├── CHANGELOG.md
└── LICENSE
```

## 4. Getting Started

Include the main header:

```cpp
#include "Reorite.h"
```

A basic Reorite application:

```cpp
#include "Reorite.h"

int main(){

    Reorite::Window::name = "My Reorite Project";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    Reorite::System::GPU = true;
    Reorite::System::Vsync = true;

    if(!Reorite::Start::Init()){
        return 1;
    }

    while(Reorite::Running()){

        Reorite::Update();

        Reorite::Draw::Rectangle(100, 100, 200, 100);

        Reorite::Render();
    }

    Reorite::cleanup();

    return 0;
}
```

## 5. Initialization

Initialize Reorite using:

```cpp
Reorite::Start::Init();
```

The function returns a `bool`:

- `true`: Initialization succeeded.
- `false`: Initialization failed.

Always check the result before starting the application loop.

### Initialization Parameters

```cpp
Reorite::Start::Init(saveConfig, loadConfig);
```

| Parameter | Type | Default | Description |
|---|---|---|---|
| `saveConfig` | `bool` | `true` | Saves current configuration to a JSON file. |
| `loadConfig` | `bool` | `false` | Loads configuration from an existing JSON file. |

Example:

```cpp
Reorite::Start::Init(true, false);
```

**Important:** In the current implementation, configuration loading happens after SDL creates the window and renderer. Therefore, values loaded from the JSON file do not automatically reconfigure the already-created window or renderer.

## 6. Window Configuration

Configure the window before calling `Start::Init()`.

| Variable | Type | Default |
|---|---|---|
| `Reorite::Window::name` | `std::string` | `"Reorite Engine"` |
| `Reorite::Window::width` | `int` | `800` |
| `Reorite::Window::height` | `int` | `600` |

Example:

```cpp
Reorite::Window::name = "My Visual Novel";
Reorite::Window::width = 1280;
Reorite::Window::height = 720;
```

These values are used when creating the SDL2 window.

## 7. System Configuration

Reorite provides two renderer settings:

| Variable | Type | Default | Description |
|---|---|---|---|
| `Reorite::System::GPU` | `bool` | `false` | Selects accelerated or software rendering. |
| `Reorite::System::Vsync` | `bool` | `true` | Requests synchronized frame presentation. |

Example:

```cpp
Reorite::System::GPU = true;
Reorite::System::Vsync = true;
```

When GPU is enabled, Reorite requests SDL's accelerated renderer. Otherwise, it requests the software renderer.

Actual hardware support depends on the system and SDL2 backend.

## 8. Background and Drawing Colors

Reorite provides two color configurations.

### Background Color

`Reorite::Color` controls the background color cleared by `Reorite::Update()`.

| Variable | Default |
|---|---:|
| `colorR` | `0` |
| `colorG` | `0` |
| `colorB` | `0` |
| `Alpha` | `255` |

Example:

```cpp
Reorite::Color::colorR = 25;
Reorite::Color::colorG = 25;
Reorite::Color::colorB = 40;
Reorite::Color::Alpha = 255;
```

### Drawing Color

`Reorite::MainRectColor` controls the shared color used by the current drawing primitives.

```cpp
Reorite::MainRectColor::colorR = 255;
Reorite::MainRectColor::colorG = 100;
Reorite::MainRectColor::colorB = 50;
Reorite::MainRectColor::Alpha = 255;
```

Color channels are clamped to the range 0–255 when applied.

**Note:** Individual per-object drawing colors are not currently implemented.

## 9. Drawing API

All drawing operations should be performed between:

```cpp
Reorite::Update();
```

and:

```cpp
Reorite::Render();
```

### Point

Draws a single point.

```cpp
Reorite::Draw::Point(x, y);
```

Example:

```cpp
Reorite::Draw::Point(50, 50);
```

### Line

Draws a line between two coordinates.

```cpp
Reorite::Draw::Line(x1, y1, x2, y2);
```

Example:

```cpp
Reorite::Draw::Line(100, 100, 300, 200);
```

### Horizontal Line

```cpp
Reorite::Draw::HorizontalLine(x, y, width);
```

### Vertical Line

```cpp
Reorite::Draw::VerticalLine(x, y, height);
```

### Filled Rectangle

```cpp
Reorite::Draw::Rectangle(x, y, width, height);
```

### Rectangle Outline

```cpp
Reorite::Draw::RectangleBound(x, y, width, height);
```

### Circle Outline

```cpp
Reorite::Draw::Circle(x, y, radius);
```

### Filled Circle

```cpp
Reorite::Draw::FilledCircle(x, y, radius);
```

### Drawing API Reference

| Function | Description |
|---|---|
| `Point(x, y)` | Draws a point. |
| `Line(x1, y1, x2, y2)` | Draws a line. |
| `HorizontalLine(x, y, width)` | Draws a horizontal line. |
| `VerticalLine(x, y, height)` | Draws a vertical line. |
| `Rectangle(x, y, w, h)` | Draws a filled rectangle. |
| `RectangleBound(x, y, w, h)` | Draws a rectangle outline. |
| `Circle(x, y, radius)` | Draws a circle outline. |
| `FilledCircle(x, y, radius)` | Draws a filled circle. |

**Coordinate System:** `(0, 0)` is the top-left corner. X increases towards the right, and Y increases downwards.

## 10. Configuration Save & Load

Reorite uses `nlohmann/json` to handle configuration files.

Configuration files are stored in:

```text
Reorite JSON/
└── Renderer Configuration.json
```

The configuration contains:

- Window title.
- Window width.
- Window height.
- VSync setting.
- GPU setting.

The engine provides these internal functions through its configuration module:

```cpp
ReoriteSystem::Save();
ReoriteSystem::Load();
```

The `Start::Init()` parameters can request saving or loading automatically.

## 11. Application Loop

Reorite provides four main application functions:

| Function | Description |
|---|---|
| `Start::Init()` | Initializes SDL, SDL_image, the window and renderer. |
| `Running()` | Processes SDL events and checks whether the application should continue. |
| `Update()` | Applies the background color and clears the current frame. |
| `Render()` | Presents the current frame. |
| `cleanup()` | Releases the renderer, window and SDL resources. |

Recommended application structure:

```cpp
if(!Reorite::Start::Init()){
    return 1;
}

while(Reorite::Running()){

    Reorite::Update();

    // Drawing operations

    Reorite::Render();
}

Reorite::cleanup();
```

## 12. About and License

Reorite provides information functions:

```cpp
Reorite::About::Engine();
Reorite::About::License();
Reorite::About::LibrariesUsed();
```

The project is distributed under the MIT License.

See the repository's `LICENSE` file for the complete license terms.

## 13. Image Loading

Reorite provides an image texture API through:

```cpp
Reorite::Image::Texture
```

It currently uses SDL2_image for PNG loading.

For setup, usage examples, drawing dimensions and cleanup, see:

**[Image Loading Documentation](Image%20Example/IMAGE_DOC.md)**

## 14. Current Limitations

Reorite is still under active development.

- Current helper code uses Windows API.
- PNG image support is currently initialized through SDL2_image.
- Drawing primitives share one global drawing color.
- Individual per-object colors are not implemented.
- Changing window settings after initialization does not automatically recreate the window.
- Configuration loading currently happens after window and renderer creation.
- Visual Novel-specific systems are still under development.

---

**Reorite Engine**  
*Developed by PSKiNGxd*
