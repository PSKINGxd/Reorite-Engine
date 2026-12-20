# Reorite Engine — Font Renderer

The Reorite Font Renderer provides basic text rendering through SDL2_ttf. It is a low-level text utility, not a dialogue system. The developer controls the text content, color, and drawing position.

## 1. Requirements

- C++17 or newer
- SDL2
- SDL2_ttf
- Reorite Engine initialized successfully

Link SDL2_ttf when building. For an MSYS2 UCRT64 build, the relevant linker flags include:

```bash
-lmingw32 -lSDL2 -lSDL2_ttf
```

Include the engine header:

```cpp
#include "Reorite.h"
```

The font API is available in the `ReoriteText` namespace.

## 2. Initialization

Initialize Reorite before loading or drawing fonts:

```cpp
if (!Reorite::Start::Init(false, true)) {
    return 1;
}
```

The engine initializes SDL_ttf during `Reorite::Start::Init()`. Do not call `TTF_Init()` again for each Font object, and do not call `TTF_Quit()` while Font objects are still in use.

## 3. Loading a Font

Create a Font object and call `Load()`:

```cpp
ReoriteText::Font text;

text.Load("docs/Roboto-Regular.ttf", 24, "Hello from Reorite!");
```

Function signature:

```cpp
bool Load(const char* FontFilePath, int size, const char* text);
```

| Parameter | Description |
|---|---|
| `FontFilePath` | Path to a font file supported by SDL_ttf. |
| `size` | Font point size passed to SDL_ttf. |
| `text` | Text to render into the texture. |

The current implementation creates a text texture when `Load()` is called. It does not provide a separate `SetText()` method. To change the text, call `Load()` again with the new text.

The current `Load()` implementation calls `Cleanup()` first, so loading into the same object replaces its previous font and texture.

## 4. Font Color

The Font object exposes an SDL color:

```cpp
text.color = {255, 255, 255, 255}; // RGBA: white
text.Load("docs/Roboto-Regular.ttf", 24, "White text");
```

Set the color before calling `Load()`, because the text surface and texture are generated during that call.

Changing `color` after loading does not recolor the already-created texture; call `Load()` again to render the text with the new color.

## 5. Drawing Text

Call `Draw(x, y)` inside the rendering loop, after `Reorite::Update()` and before `Reorite::Render()`:

```cpp
while (Reorite::Running()) {
    Reorite::Update();

    text.Draw(60, 20);

    Reorite::Render();
}
```

Function signature:

```cpp
void Draw(int x, int y);
```

- `x`: horizontal pixel coordinate.
- `y`: vertical pixel coordinate.
- The origin `(0, 0)` is the top-left corner of the window.
- X increases to the right.
- Y increases downward.

The renderer uses the text texture's queried width and height. You do not provide a destination width or height to `Draw()`.

### Keeping text inside the window

The text is drawn starting at `(x, y)`. If it extends past the right or bottom edge, the part outside the render target will not be visible.

For a window of width `W` and height `H`, keep the text within the window by ensuring:

- `x >= 0` and `y >= 0`
- `x + textWidth <= W`
- `y + textHeight <= H`

For example, with an 800×600 window, `Draw(60, 20)` starts 60 pixels from the left and 20 pixels from the top.

## 6. Cleanup and Resource Lifetime

Call `Cleanup()` when you are finished with the Font object:

```cpp
text.Cleanup();
Reorite::cleanup();
```

The Font class also has a destructor that calls `Cleanup()` automatically when the object goes out of scope.

**Important:** Destroy Font objects or call their `Cleanup()` methods before `Reorite::cleanup()` destroys the SDL renderer. SDL textures must be destroyed while their renderer is still valid.

Do not call `TTF_Quit()` from an individual Font object. SDL_ttf is initialized and shut down by the engine lifecycle.

## 7. Complete Example

```cpp
#include "Reorite.h"

int main() {
    Reorite::Window::name = "Reorite Font Test";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    if (!Reorite::Start::Init(false, true)) {
        return 1;
    }

    ReoriteText::Font text;
    text.color = {255, 255, 255, 255};

    if (!text.Load("docs/Roboto-Regular.ttf", 24,
                   "Hello from Reorite Font Renderer!")) {
        Reorite::cleanup();
        return 1;
    }

    while (Reorite::Running()) {
        Reorite::Update();

        text.Draw(60, 20);

        Reorite::Render();
    }

    text.Cleanup();
    Reorite::cleanup();

    return 0;
}
```

## 8. API Reference

| Member | Description |
|---|---|
| `SDL_Color color` | Text color used when the text texture is generated. |
| `Load(path, size, text)` | Loads a font and creates a texture containing the supplied text. Returns a boolean status. |
| `Draw(x, y)` | Draws the generated text texture at the specified pixel position. |
| `Cleanup()` | Destroys the text texture and closes the font resource. |
| `~Font()` | Automatically calls `Cleanup()` when the object is destroyed. |

## 9. Current Scope and Limitations

- This is a Font Renderer, not a dialogue system.
- It renders the text supplied to `Load()`; dialogue progression, speaker names, choices, and text reveal are not included.
- The current API creates one text texture per Font object.
- Text position is controlled by the developer through `Draw(x, y)`.
- The current implementation does not expose text measurement, alignment, wrapping, or a separate text-update method.
- Use a valid font path relative to the program's working directory, or provide an absolute path.

---

**Reorite Engine — Font Renderer**  
*Developed by PSKiNGxd*