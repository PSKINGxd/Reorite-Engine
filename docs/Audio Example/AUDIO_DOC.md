# Reorite Engine — Audio Documentation

## Overview

The Reorite Audio system provides background music playback through SDL2_mixer.

It uses `Mix_Music` to load and manage music resources.

Unlike SFX, which is intended for simultaneous sound effects, the Music system uses SDL_mixer's dedicated music playback channel.

Features include:
- Loading music files.
- Playing background music.
- Infinite or repeated playback.
- Stopping playback.
- Pausing and resuming music.
- Adjusting music volume.
- Releasing music resources.

## Requirements

- Reorite Engine
- SDL2
- SDL2_mixer
- C++17 or newer

## Supported Audio Formats

Reorite requests these SDL_mixer decoder flags during initialization:

| Format | Extension |
|---|---|
| MPEG Audio Layer III | `.mp3` |
| Ogg Vorbis | `.ogg` |
| Free Lossless Audio Codec | `.flac` |
| WavPack | `.wv` |

WAV is also supported by SDL_mixer's music loader where the installed build provides that format.

**Note:** Actual format availability depends on the SDL_mixer version, build configuration and available decoder libraries.

## Include

```cpp
#include "Reorite.h"
```

The Audio header is included automatically through the main Reorite header.

## Namespace

```cpp
Reorite::Audio
```

## Class: Music

The `Music` class manages an individual music resource.

### 1. Load()

```cpp
bool Load(const char* filepath);
```

Loads a music file into memory.

**Parameter:**

| Parameter | Type | Description |
|---|---|---|
| `filepath` | `const char*` | Path to the music file. |

**Return value:**

| Value | Description |
|---|---|
| `true` | Music loaded successfully. |
| `false` | Music loading failed. |

**Behavior:**
- Releases previously loaded music.
- Loads the requested file using `Mix_LoadMUS()`.
- Displays an error message if loading fails.

**Example:**

```cpp
Reorite::Audio::Music BGM;

if(!BGM.Load("assets/background.mp3")){
    return 1;
}
```

### 2. Play()

```cpp
void Play(int loops = -1);
```

Starts music playback.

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

The default value is `-1`, meaning music repeats indefinitely.

**Example:**

```cpp
BGM.Play();
```

To play only once:

```cpp
BGM.Play(0);
```

### 3. Stop()

```cpp
static void Stop();
```

Stops the currently playing music.

**Example:**

```cpp
Reorite::Audio::Music::Stop();
```

**Note:** This is a static function. It controls SDL_mixer's global music channel, not an individual `Music` object.

### 4. Pause()

```cpp
static void Pause();
```

Pauses the currently playing music.

**Example:**

```cpp
Reorite::Audio::Music::Pause();
```

### 5. Resume()

```cpp
static void Resume();
```

Resumes previously paused music.

**Example:**

```cpp
Reorite::Audio::Music::Resume();
```

### 6. Volume()

```cpp
static void Volume(int volume);
```

Changes the volume of music playback.

**Parameter:**

| Parameter | Type | Description |
|---|---|---|
| `volume` | `int` | SDL_mixer music volume. |

Volume range:

| Value | Description |
|---|---|
| `0` | Silent |
| `64` | Approximately half volume |
| `128` | Maximum volume |

SDL_mixer uses a volume range of `0–128`, not `0–100`.

**Example:**

```cpp
Reorite::Audio::Music::Volume(64);
```

### 7. Unload()

```cpp
void Unload();
```

Releases the loaded music resource from memory.

**Example:**

```cpp
BGM.Unload();
```

Calling `Unload()` when no music is loaded is safe.

### 8. Destructor

```cpp
~Music();
```

Automatically calls `Unload()` when the `Music` object is destroyed.

This releases the associated `Mix_Music` resource.

## Complete Example

```cpp
#include "Reorite.h"

int main(){

    Reorite::Window::name = "Audio Example";

    if(!Reorite::Start::Init()){
        return 1;
    }

    Reorite::Audio::Music BGM;

    if(!BGM.Load("assets/background.mp3")){
        Reorite::cleanup();
        return 1;
    }

    BGM.Play();

    while(Reorite::Running()){

        Reorite::Update();

        // Music controls can be called when required.
        // Reorite::Audio::Music::Pause();
        // Reorite::Audio::Music::Resume();

        Reorite::Render();
    }

    Reorite::Audio::Music::Stop();

    BGM.Unload();

    Reorite::cleanup();

    return 0;
}
```

## Important Notes

- Only one SDL_mixer music channel is available for music playback.
- Static controls affect the global music channel.
- Calling `Play()` without loading a music file does nothing.
- `Volume()` changes music volume, not SFX volume.
- Music playback requires an initialized SDL_mixer audio device.
- Avoid copying `Music` objects because they own a raw audio-resource pointer.
- Release music resources before shutting down SDL_mixer.

---

**Reorite Engine**  
*Developed by PSKiNGxd*