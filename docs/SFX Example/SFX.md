# Reorite Engine — SFX Documentation

## Overview

The Reorite SFX system provides sound-effect playback using SDL2_mixer.

It uses `Mix_Chunk` to load sound data into memory and play it through available mixer channels.

SFX is designed for short audio events such as:
- Button clicks
- Character voice clips
- UI notifications
- Game sound effects
- Environmental sounds

## Requirements

- Reorite Engine
- SDL2
- SDL2_mixer
- C++17 or newer

## Supported Audio Formats

The engine requests the following SDL_mixer decoder support during initialization:

| Format | Extension |
|---|---|
| MPEG Audio Layer III | `.mp3` |
| Ogg Vorbis | `.ogg` |
| Free Lossless Audio Codec | `.flac` |
| WavPack | `.wv` |
| Waveform Audio | `.wav` |

**Note:** Actual format availability depends on the SDL_mixer build and its available decoders. The engine does not perform its own extension validation.

## Include

```cpp
#include "Reorite.h"
```

The SFX header is included automatically through the main Reorite header.

## Namespace

```cpp
Reorite::Audio
```

## Class: SFX

The `SFX` class manages an individual sound-effect resource.

### 1. Load()

```cpp
void Load(const char* wavfilepath);
```

Loads an audio file into memory.

**Parameter:**

| Parameter | Type | Description |
|---|---|---|
| `wavfilepath` | `const char*` | Path to the audio file. |

**Behavior:**
- Releases the previously loaded sound, if any.
- Loads the requested audio file using `Mix_LoadWAV()`.
- Displays an error message if loading fails.

**Example:**

```cpp
Reorite::Audio::SFX Click;

Click.Load("assets/click.wav");
```

**Important:** `Load()` returns `void`. It does not provide a Boolean success value.

### 2. Play()

```cpp
void Play(int loops);
```

Plays the loaded sound effect.

**Parameter:**

| Parameter | Type | Description |
|---|---|---|
| `loops` | `int` | Number of additional playback repetitions. |

Loop values:

| Value | Behavior |
|---|---|
| `0` | Play once |
| `1` | Play twice |
| `2` | Play three times |
| `-1` | Repeat indefinitely |

SFX playback uses `Mix_PlayChannel(-1, ...)`, allowing SDL_mixer to select an available channel.

**Example:**

```cpp
Click.Play(0);
```

Multiple sound effects can play simultaneously using different mixer channels.

### 3. Unload()

```cpp
void Unload();
```

Releases the loaded sound resource from memory.

**Example:**

```cpp
Click.Unload();
```

Calling `Unload()` when no sound is loaded is safe.

### 4. Destructor

```cpp
~SFX();
```

Automatically calls `Unload()` when the SFX object is destroyed.

This prevents the loaded `Mix_Chunk` from remaining allocated after the object's lifetime ends.

## Complete Example

```cpp
#include "Reorite.h"

int main(){

    Reorite::Window::name = "SFX Example";

    if(!Reorite::Start::Init()){
        return 1;
    }

    Reorite::Audio::SFX Click;

    Click.Load("assets/click.wav");

    while(Reorite::Running()){

        Reorite::Update();

        // Play sound when required.
        // Click.Play(0);

        Reorite::Render();
    }

    Click.Unload();

    Reorite::cleanup();

    return 0;
}
```

## Important Notes

- Audio playback requires an initialized SDL_mixer audio device.
- SFX uses `Mix_Chunk`, which stores decoded audio data in memory.
- The class does not currently provide Pause(), Stop(), or Volume() methods.
- Always release audio resources before shutting down SDL_mixer.
- Avoid copying SFX objects because they own a raw audio-resource pointer.

---

**Reorite Engine**  
*Developed by PSKiNGxd*