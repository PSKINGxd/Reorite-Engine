# Reorite Engine — Image Loading

Reorite provides a basic image texture API using SDL2 and SDL2_image.

The image loading module allows developers to load PNG/JPG/JPEG/WEBP images and render them inside the Reorite application loop.

## Contents

1. Requirements
2. Initialization
3. Loading an Image
4. Drawing an Image
5. Unloading an Image
6. Complete Example
7. API Reference
8. Important Notes

---

## 1. Requirements

Image loading requires:

- SDL2
- SDL2_image
- C++17 compatible compiler

Reorite currently initializes PNG support through SDL2_image.

Make sure SDL2_image is installed and linked during compilation.

### Compilation

Example using MSYS2 UCRT64:

```bash
g++ main.cpp -o Reorite.exe -std=c++17 -mconsole -I . -lmingw32 -lSDL2_image -lSDL2
```

## 2. Initialization

The image module is included through the main header:

```cpp
#include "Reorite.h"
```

During `Reorite::Start::Init()`, the engine initializes PNG/JPG/WEBP support using:

```cpp
IMG_Init(imgFlags); //variable is in `helper.hpp` file
```

If image initialization fails, `Start::Init()` returns `false`.

Always check initialization before loading images:

```cpp
if(!Reorite::Start::Init()){
    return 1;
}
```

## 3. Loading an Image

Create an image texture object:

```cpp
Reorite::Image::Texture background;
```

Load an image using:

```cpp
background.Load("Asset/background.png");
```

The current `Load()` function accepts a `const char*` file path.

Example:

```cpp
Reorite::Image::Texture logo;

logo.Load("docs/reorite-engine-logo.png");
```

The image is loaded into an SDL surface and then converted into an SDL texture for rendering.

**Important:** Load images before entering the main application loop. Do not repeatedly load the same image every frame.

## 4. Drawing an Image

Reorite provides two `Draw()` overloads.

### 4.1 Draw Using Window Dimensions

```cpp
background.Draw(x, y);
```

Example:

```cpp
background.Draw(100, 100);
```

The current implementation uses:

```cpp
Reorite::Window::width
Reorite::Window::height
```

as the destination dimensions.

Therefore, the image is stretched to the configured window dimensions.

### 4.2 Draw Using Custom Dimensions

```cpp
background.Draw(x, y, width, height);
```

Example:

```cpp
background.Draw(100, 100, 256, 256);
```

This allows you to choose the destination position and dimensions manually.

### 4.3 Main Loop Usage

Image drawing should happen between `Reorite::Update()` and `Reorite::Render()`.

```cpp
while(Reorite::Running()){

    Reorite::Update();

    background.Draw(0, 0);

    Reorite::Render();
}
```

The texture is reused every frame. It does not need to be loaded again.

## 5. Unloading an Image

After finishing with an image, release its texture:

```cpp
background.Unload();
```

This destroys the SDL texture associated with the object.

Call `Unload()` before:

```cpp
Reorite::cleanup();
```

The renderer must still exist when the texture is destroyed.

The current implementation does provide automatic texture cleanup through a destructor, But Still `Unload()` is a Good Habit & It's C++, You gotta do some work yourself.

## 6. Complete Example

```cpp
#include "Reorite.h"

int main(){

    // Window Configuration
    Reorite::Window::name = "Reorite Image Test";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    // System Configuration
    Reorite::System::renderer = Reorite::System::RendererType::Accelerated;
    Reorite::System::Vsync = true;

    // Initialize Engine
    if(!Reorite::Start::Init()){
        return 1;
    }

    // Load Image
    Reorite::Image::Texture background;

    background.Load("Asset/background.png");

    // Application Loop
    while(Reorite::Running()){

        Reorite::Update();

        // Draw using configured window dimensions
        background.Draw(0, 0);

        // Draw using custom dimensions
        // background.Draw(100, 100, 256, 256);

        Reorite::Render();
    }

    // Release Image Texture
    background.Unload();

    // Cleanup Engine
    Reorite::cleanup();

    return 0;
}
```

## 7. API Reference

### `Reorite::Image::Texture`

| Function | Description |
|---|---|
| `Texture()` | Creates an empty texture object. |
| `Load(const char* file)` | Loads an image from a file path. |
| `Draw(int x, int y)` | Draws using configured window dimensions. |
| `Draw(int x, int y, int w, int h)` | Draws using custom dimensions. |
| `Unload()` | Destroys the loaded texture. |

### Supported Image Format

| Format | Current Status |
|---|---|
| PNG | Initialized and intended to be supported. |
| JPEG | Initialized and Intended to be Supported. |
| BMP | Not documented as a supported engine feature. |
| GIF | supported by this API but no function is maded for this |

## 8. Important Notes

1. Initialize Reorite before loading images.
2. Load images before the main loop whenever possible.
3. Do not load images repeatedly inside the rendering loop.
4. Call `Draw()` between `Update()` and `Render()`.
5. Call `Unload()` before `Reorite::cleanup()`.
6. Keep the image file available at the specified path when the application runs.
7. The current `Load()` function reports errors using a message box; it does not return a success value.

---

**Reorite Engine**  
*Image Loading Module — Developed by PSKiNGxd*
