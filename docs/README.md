# Reorite Engine Documentation <img src="reorite-mark.svg" width="2%" alt="Reorite Engine Mark">

**Reorite Engine** is an open-source, code-first Visual Novel Engine project inspired by Ren'Py. It is written in C++ and built on SDL2.

> **Development status:** Under development  
> **Project focus:** A simple, code-oriented API for visual novels and 2D applications.

For the image and font APIs, see:
- [Image Documentation](Image%20Example/IMAGE_DOC.md)
- [Font Documentation](Font%20Example/FONT_DOC.md)

---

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
13. Current Limitations
14. Platform Status

---

## 1. Overview

Reorite is a C++ Visual Novel Engine project that uses SDL2 for window management, input and rendering.

The engine exposes its API through the main header:

```cpp
#include "Reorite.h"
```

The public API is provided through the `Reorite` namespace.

### Current features

- SDL2-based window and renderer initialization.
- Configurable window dimensions and title.
- Accelerated or software renderer selection.
- VSync configuration.
- Basic 2D drawing primitives.
- JSON-based configuration saving and loading.
- Image loading through SDL2_image.
- Text rendering through SDL2_ttf.
- Keyboard and mouse input support.

Some systems are still evolving. Check the source and the separate image/font documentation for the current API details.

## 2. Requirements

- C++17-compatible compiler.
- SDL2 development library.
- SDL2_image development library.
- SDL2_ttf development library.
- `nlohmann/json` (included/used by the project).

The current development environment is Windows with MSYS2 UCRT64. The source has been moved away from the previously used Windows MessageBox API and now uses SDL's message-box API. However, Linux and macOS builds have not yet been verified, so cross-platform support should be considered work in progress.

### Compilation example: MSYS2 UCRT64

The following is an example command for a project that uses the engine's image and font features:

```bash
g++ main.cpp -o Reorite.exe -std=c++17 -mconsole -I . -lmingw32 -lSDL2_image -lSDL2_ttf -lSDL2
```

Make sure the required SDL2 development packages are installed and that the compiler can find their headers and libraries. Link only the SDL libraries required by the features used in your program.

> This is a manual MSYS2 example, not a universal build command for every operating system or compiler.

## 3. Project Structure

The repository is organized into separate folders for core code and feature modules. The exact contents may change as development continues.

```text
Reorite-Engine/
├── Reorite.h
├── src/
│   ├── helper.hpp
│   └── window.hpp
├── lib/
│   ├── drawing.hpp
│   ├── initializer.hpp
│   └── saveload.hpp
├── image/
│   └── loadimage.hpp
├── fonts/
│   └── fonts.hpp
├── input/
│   ├── keyboard.hpp
│   └── mouse.hpp
├── docs/
├── README.md
├── DEVELOPMENT.md
├── DEPENDENCY.md
└── CHANGELOG.md
```

This is a simplified overview; consult the repository for the authoritative current file list.

## 4. Getting Started

Include the main header:

```cpp
#include "Reorite.h"
```

A basic application structure:

```cpp
#include "Reorite.h"

int main(){

    Reorite::Window::name = "My Reorite Project";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    Reorite::System::renderer = Reorite::System::RendererType::Accelerated;
    Reorite::System::Vsync = true;

    if(!Reorite::Start::Init()){
        return 1;
    }

    while(Reorite::Running()){

        Reorite::Update();

        Reorite2D::Draw::Rectangle(100, 100, 200, 100);

        Reorite::Render();
    }

    Reorite::cleanup();

    return 0;
}
```

## 5. Initialization

Initialize the engine using:

```cpp
Reorite::Start::Init();
```

The function returns a `bool`:

- `true`: initialization succeeded.
- `false`: initialization failed.

Check the return value before entering the application loop.

### Initialization parameters

```cpp
Reorite::Start::Init(saveConfig, loadConfig);
```

| Parameter | Type | Default | Description |
|---|---|---:|---|
| `saveConfig` | `bool` | `true` | Requests saving the current configuration. |
| `loadConfig` | `bool` | `false` | Requests loading an existing configuration. |

Example:

```cpp
Reorite::Start::Init(true, false);
```

**Initialization order:** In the current implementation, the configuration load is performed before SDL initialization and before the window and renderer are created. This means loaded settings can be applied to the values used during creation. If you enable configuration loading, set your desired defaults before calling `Init()`; the loaded configuration may replace them.

## 6. Window Configuration

Set the window configuration before calling `Start::Init()`.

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

These values are used when the SDL2 window is created. Changing the variables after initialization does not automatically recreate or resize the existing window.

## 7. System Configuration

Reorite provides renderer configuration through `Reorite::System::Renderer` and `Reorite::System::Vsync`.

### Renderer Settings

| Variable | Type | Default | Description |
|---|---|---|---|
| `Reorite::System::renderer` | `RendererType` | `Software` | Selects between hardware-accelerated and software rendering. |
| `Reorite::System::Vsync` | `bool` | `false` | Requests synchronized frame presentation. |

### RendererType

```cpp
enum class RendererType
{
    Software,
    Accelerated
};
```

### Example

```cpp
Reorite::System::renderer = Reorite::System::RendererType::Accelerated;

Reorite::System::Vsync = true;
```

To use software rendering:

```cpp
Reorite::System::renderer = Reorite::System::RendererType::Software;
```

**Note:** `Accelerated` requests hardware-accelerated rendering through SDL. Actual hardware acceleration depends on the system and available SDL rendering drivers.

## 8. Background and Drawing Colors

Reorite provides background and drawing color settings.

### Background color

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

### Drawing color

`Reorite::MainRectColor` controls the shared color used by the current drawing primitives.

```cpp
Reorite::MainRectColor::colorR = 255;
Reorite::MainRectColor::colorG = 100;
Reorite::MainRectColor::colorB = 50;
Reorite::MainRectColor::Alpha = 255;
```

Color channels are clamped to the range 0–255 when applied.

> Individual per-object drawing colors are not currently available in the basic drawing API.

## 9. Drawing API

Perform drawing operations between:

```cpp
Reorite::Update();
```

and:

```cpp
Reorite::Render();
```

### Available drawing functions

```cpp
Reorite2D::Draw::Point(x, y);
Reorite2D::Draw::Line(x1, y1, x2, y2);
Reorite2D::Draw::HorizontalLine(x, y, width);
Reorite2D::Draw::VerticalLine(x, y, height);
Reorite2D::Draw::Rectangle(x, y, width, height);
Reorite2D::Draw::RectangleBound(x, y, width, height);
Reorite2D::Draw::Circle(x, y, radius);
Reorite2D::Draw::FilledCircle(x, y, radius);
```

| Function | Description |
|---|---|
| `Point(x, y)` | Draws a point. |
| `Line(x1, y1, x2, y2)` | Draws a line between two coordinates. |
| `HorizontalLine(x, y, width)` | Draws a horizontal line. |
| `VerticalLine(x, y, height)` | Draws a vertical line. |
| `Rectangle(x, y, w, h)` | Draws a filled rectangle. |
| `RectangleBound(x, y, w, h)` | Draws a rectangle outline. |
| `Circle(x, y, radius)` | Draws a circle outline. |
| `FilledCircle(x, y, radius)` | Draws a filled circle. |

**Coordinate system:** `(0, 0)` is the top-left corner. X increases to the right and Y increases downwards.

## 10. Configuration Save & Load

Reorite uses `nlohmann/json` for configuration handling.

The configuration module provides:

```cpp
ReoriteSaveLoad::Save();
ReoriteSaveLoad::Load();
```

The `Start::Init()` parameters can request saving or loading automatically.

The configuration stores engine settings such as:

- Window title.
- Window width and height.
- VSync setting.
- GPU renderer setting.

The configuration file location and exact serialization details are implementation-specific; check `lib/saveload.hpp` if you need to inspect or modify the current format.

## 11. Application Loop

The main application functions are:

| Function | Description |
|---|---|
| `Start::Init()` | Initializes the engine and its SDL resources. |
| `Running()` | Processes events and reports whether the application should continue. |
| `Update()` | Applies the background color and clears the current frame. |
| `Render()` | Presents the current frame. |
| `cleanup()` | Releases the renderer, window and SDL-related resources. |

Recommended structure:

```cpp
if(!Reorite::Start::Init()){
    return 1;
}

while(Reorite::Running()){

    Reorite::Update();

    // Drawing and other frame operations go here.

    Reorite::Render();
}

Reorite::cleanup();
```

Release resources that depend on the renderer, such as textures, before calling `Reorite::cleanup()`.

## 12. About and License

Reorite provides information functions:

```cpp
Reorite::About::Engine();
Reorite::About::License();
Reorite::About::LibrariesUsed();
```

The project is distributed under the MIT License. See the repository's `LICENSE` file for the complete license terms.

## 13. Current Limitations

Reorite is under active development. Current limitations include:

- Cross-platform builds have not yet been verified on Linux and macOS.
- Drawing primitives currently share a global drawing color.
- Individual per-object drawing colors are not implemented in the basic drawing API.
- Changing window configuration variables after initialization does not automatically recreate the window.
- Renderer and VSync behavior can vary by SDL version and platform backend.
- Visual Novel-specific systems and APIs are still being developed.

For the latest implementation status, see [DEVELOPMENT.md](../DEVELOPMENT.md).

## 14. Platform Status

| Platform | Status |
|---|---|
| Windows | Current development environment |
| Linux | Not yet verified |
| macOS | Not yet verified |

The use of SDL APIs instead of a Windows-only message-box API is a portability improvement. It does not, by itself, establish complete platform support. Platform support should be updated only after the project has been built and tested on the relevant operating system.

---

**Reorite Engine**  
*Developed by PSKiNGxd*
