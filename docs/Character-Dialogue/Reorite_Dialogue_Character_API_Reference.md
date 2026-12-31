# Reorite Engine — Dialogue & Character API Reference

This document describes the `ReoriteText::Dialogue` and `ReoriteVN::Character` classes provided by Reorite Engine.

Both APIs use SDL2 and SDL_ttf for text rendering.

---

## 1. ReoriteText::Dialogue

**Header:** `fonts/dialogue.hpp`

**Namespace:** `ReoriteText`

The `Dialogue` class provides basic text rendering functionality. It loads a font, generates a texture from a text string, and draws that texture using the engine's active SDL renderer.

### 1.1 Declaration

```cpp
namespace ReoriteText {
    class Dialogue;
}
```

### 1.2 Public Members

#### `SDL_Color Color`

```cpp
SDL_Color Color = {255, 255, 255, 255};
```

Controls the color used when rendering text.

The default color is white with full opacity.

**Example:**

```cpp
ReoriteText::Dialogue dialogue;
dialogue.Color = {255, 0, 0, 255};
```

Set the color before calling `SetText()` because the color is applied when the text texture is generated.

### 1.3 Public Methods

#### `Load()`

```cpp
bool Load(const char* file, int size);
```

Loads a font using SDL_ttf.

**Parameters:**

| Parameter | Type | Description |
|---|---|---|
| `file` | `const char*` | Path to the font file. |
| `size` | `int` | Font size. |

**Return value:**

- `true` — Font loaded successfully.
- `false` — Font loading failed.

**Behaviour:**

- Unloads previously loaded resources.
- Opens the specified font using `TTF_OpenFont()`.
- Displays a warning and message box if loading fails.

**Example:**

```cpp
ReoriteText::Dialogue dialogue;

if (!dialogue.Load("assets/fonts/Arial.ttf", 18)) {
    // Font loading failed.
}
```

#### `SetText()`

```cpp
void SetText(const char* text);
```

Generates a text texture from the supplied string.

**Parameters:**

| Parameter | Type | Description |
|---|---|---|
| `text` | `const char*` | Text to render. |

**Behaviour:**

1. Checks whether the text and font are valid.
2. Destroys the previously generated texture.
3. Renders the text using `TTF_RenderText_Blended()`.
4. Creates an SDL texture from the generated surface.
5. Frees the temporary surface.

**Important:**

This method returns `void`. It does not directly report whether texture generation succeeded.

Calling this method with a null string or before loading a font does nothing.

**Example:**

```cpp
dialogue.SetText("Hello, World!");
```

#### `Draw()`

```cpp
void Draw(int x, int y);
```

Draws the generated text texture at the specified coordinates.

**Parameters:**

| Parameter | Type | Description |
|---|---|---|
| `x` | `int` | Horizontal position. |
| `y` | `int` | Vertical position. |

The texture's original width and height are used automatically.

Calling `Draw()` without a valid texture does nothing.

**Example:**

```cpp
dialogue.Draw(100, 150);
```

#### `Unload()`

```cpp
void Unload();
```

Releases resources owned by the Dialogue object.

It closes the loaded font, frees any remaining surface, and destroys the generated texture.

This method can safely be called when resources are already unloaded.

**Example:**

```cpp
dialogue.Unload();
```

### 1.4 Destructor

```cpp
~Dialogue();
```

Automatically calls `Unload()` when the object is destroyed.

---

### 1.5 Complete Example

```cpp
#include "Reorite.h"

int main() {
    Reorite::Start::Init();

    ReoriteText::Dialogue dialogue;

    dialogue.Color = {255, 255, 255, 255};

    if (!dialogue.Load("assets/fonts/Arial.ttf", 20)) {
        return -1;
    }

    dialogue.SetText("Welcome to Reorite Engine!");

    while (Reorite::Running()) {
        Reorite::Update();

        dialogue.Draw(50, 50);

        Reorite::Render();
    }

    dialogue.Unload();

    Reorite::cleanup();
    return 0;
}
```

**Note:** Initialize Reorite Engine before using `Dialogue`, because drawing and texture creation depend on the engine's active SDL renderer.

---

## 2. ReoriteVN::Character

**Header:** `VN/Character.hpp`

**Namespace:** `ReoriteVN`

The `Character` class provides a basic visual-novel character dialogue interface.

It manages a character name and spoken dialogue using two internal `ReoriteText::Dialogue` objects.

The character name and dialogue are drawn at predefined positions relative to the renderer output size.

### 2.1 Declaration

```cpp
namespace ReoriteVN {
    class Character;
}
```

### 2.2 Public Members

#### `FontFilePath`

```cpp
inline static const char* FontFilePath = nullptr;
```

Specifies the default font file path used by `Define()`.

Because this member is static, its value is shared across all `Character` instances.

**Example:**

```cpp
ReoriteVN::Character::FontFilePath =
    "assets/fonts/Arial.ttf";
```

If no font path is supplied to `Define()`, this value is used.

It must point to a valid font file before being used as the default.

#### `CharacterNameColor`

```cpp
SDL_Color CharacterNameColor = {255, 255, 255, 255};
```

Controls the color of the character's displayed name.

The default color is white with full opacity.

**Example:**

```cpp
ReoriteVN::Character character;

character.CharacterNameColor = {255, 200, 100, 255};
```

Set this value before calling `Define()`. The color is copied to the internal name renderer during definition.

### 2.3 Public Methods

#### `GetFontSize()`

```cpp
int GetFontSize();
```

Returns the character's currently stored base font size.

**Return value:**

`int` — The font size stored by `Define()`.

**Example:**

```cpp
int size = character.GetFontSize();
```

The default stored size is `12`.

#### `Define()`

```cpp
bool Define(
    const char* CharacterName,
    const char* FontFile = FontFilePath,
    int FontSize = 12
);
```

Defines a character by assigning its name, font file, and font size.

**Parameters:**

| Parameter | Type | Default | Description |
|---|---|---|---|
| `CharacterName` | `const char*` | Required | Character's displayed name. |
| `FontFile` | `const char*` | `FontFilePath` | Path to the font file. |
| `FontSize` | `int` | `12` | Base dialogue font size. |

**Return value:**

- `true` — Character definition and font loading succeeded.
- `false` — Invalid arguments or font loading failure.

**Behaviour:**

1. Checks the character name and font path.
2. Rejects font sizes less than or equal to zero.
3. Clamps font sizes greater than `16` to `16`.
4. Stores the character name, font path, and base font size.
5. Loads the dialogue font using the selected font size.
6. Applies `CharacterNameColor` to the internal name renderer.
7. Loads the name font using twice the base font size.
8. Generates the character name texture.

**Example:**

```cpp
ReoriteVN::Character character;

character.CharacterNameColor = {255, 200, 100, 255};

if (!character.Define(
    "Alex",
    "assets/fonts/Arial.ttf",
    12
)) {
    // Character definition failed.
}
```

**Important:**

The maximum supported base font size through this method is `16`.

If the supplied size is greater than `16`, it is automatically reduced to `16`.

The character name is rendered using twice the base font size.

For example:

| Base Font Size | Name Font Size |
|---:|---:|
| 8 | 16 |
| 10 | 20 |
| 12 | 24 |
| 16 | 32 |

#### `Say()`

```cpp
void Say(const char* text);
```

Displays dialogue spoken by the defined character.

**Parameters:**

| Parameter | Type | Description |
|---|---|---|
| `text` | `const char*` | Dialogue text to display. |

**Behaviour:**

1. Checks whether the character has been defined.
2. Checks whether the supplied text is valid.
3. Retrieves the renderer output dimensions.
4. Generates the dialogue text texture.
5. Draws the character name.
6. Draws the spoken dialogue.

**Drawing positions:**

The positions are calculated using the renderer's output height (`SH`).

| Element | X | Y |
|---|---:|---:|
| Character Name | 40 | `SH - 135` |
| Dialogue Text | 50 | `SH - 100` |

**Example:**

```cpp
character.Say("Welcome to my world!");
```

**Important performance note:**

`Say()` calls `SetText()` every time it is invoked. This means the dialogue texture is regenerated on every call.

Avoid calling `Say()` repeatedly every frame with an unchanged string when performance matters. Call it when the dialogue needs to be updated.

#### `Unload()`

```cpp
void Unload();
```

Unloads the internal character name and dialogue resources.

It releases both internal `ReoriteText::Dialogue` objects.

**Example:**

```cpp
character.Unload();
```

### 2.4 Destructor

```cpp
~Character();
```

Automatically calls `Unload()` when the object is destroyed.

---

### 2.5 Complete Example

```cpp
#include "Reorite.h"

int main() {
    Reorite::Start::Init();

    ReoriteVN::Character character;

    character.CharacterNameColor = {255, 200, 100, 255};

    if (!character.Define("Alex","assets/fonts/Arial.ttf",12)) {
        return -1;
    }

    while (Reorite::Running()) {
        Reorite::Update();

        character.Say("Welcome to Reorite Engine!");

        Reorite::Render();
    }

    character.Unload();

    Reorite::cleanup();
    return 0;
}
```

**Note:** `Say()` should be called during the rendering loop, after the frame update and before rendering is presented.

---

## 3. Using Both APIs

Both classes can be used independently or together.

For example, `Dialogue` can display additional interface text while `Character` handles character dialogue.

```cpp
#include "Reorite.h"

int main() {
    Reorite::Start::Init();

    ReoriteText::Dialogue title;
    ReoriteVN::Character character;

    title.Color = {255, 255, 255, 255};

    if (!title.Load("assets/fonts/Arial.ttf", 18)) {
        return -1;
    }

    title.SetText("REORITE VISUAL NOVEL");

    character.CharacterNameColor = {255, 200, 100, 255};

    if (!character.Define("Alex","assets/fonts/Arial.ttf",12)) {
        title.Unload();
        return -1;
    }

    while (Reorite::Running()) {
        Reorite::Update();

        title.Draw(20, 20);

        character.Say("Let's begin our adventure!");

        Reorite::Render();
    }

    character.Unload();
    title.Unload();

    Reorite::cleanup();
    return 0;
}
```

---

## 4. Important Notes & Limitations

### Dialogue

- Requires a valid SDL_ttf font.
- Uses the engine's active SDL renderer.
- Does not manage dialogue history.
- Does not provide automatic text progression.
- Does not provide a typewriter effect.
- Does not manage dialogue choices or branching conversations.
- Text textures are regenerated when `SetText()` is called.

### Character

- Requires Reorite Engine initialization before use.
- Uses the engine's active SDL renderer.
- Supports a character name and spoken dialogue.
- Uses predefined drawing coordinates.
- Does not provide character portraits or expressions.
- Does not provide dialogue history or branching choices.
- Does not provide automatic text progression or typewriter effects.
- The default font path is shared between all `Character` instances.
- Calling `Say()` regenerates the dialogue texture each time.

---

## 5. API Summary

### ReoriteText::Dialogue

| Method / Member | Type | Description |
|---|---|---|
| `Color` | `SDL_Color` | Text rendering color. |
| `Load()` | `bool` | Loads a font. |
| `SetText()` | `void` | Generates a text texture. |
| `Draw()` | `void` | Draws the text texture. |
| `Unload()` | `void` | Releases resources. |
| `~Dialogue()` | Destructor | Automatically unloads resources. |

### ReoriteVN::Character

| Method / Member | Type | Description |
|---|---|---|
| `FontFilePath` | `static const char*` | Shared default font path. |
| `CharacterNameColor` | `SDL_Color` | Character name color. |
| `GetFontSize()` | `int` | Returns the base font size. |
| `Define()` | `bool` | Defines a character. |
| `Say()` | `void` | Displays character dialogue. |
| `Unload()` | `void` | Releases character resources. |
| `~Character()` | Destructor | Automatically unloads resources. |

---

## 6. Header Availability

Both classes are included through the main Reorite Engine header:

```cpp
#include "Reorite.h"
```

Individual headers:

```cpp
#include "fonts/dialogue.hpp"
#include "VN/Character.hpp"
```

Use the main header when working with the complete Reorite Engine API.

---

**Documentation:** Reorite Engine API Reference  
**Modules:** Dialogue System & Visual Novel Character System  
**Language:** C++  
**Dependencies:** SDL2, SDL_ttf