# Reorite Engine — Development Roadmap

This document tracks the current development status, ongoing work, planned features and longer-term goals of Reorite Engine.

> **Status:** Under Development  
> **Current version:** See [CHANGELOG.md](CHANGELOG.md) for the latest recorded release.

Checklist items describe the project's intended development status. They should be changed only when the feature is implemented and checked in the current source.

## 1. Current Development

- [x] SDL2 window initialization
- [x] SDL2 renderer initialization
- [x] GPU / software renderer selection
- [x] VSync configuration
- [x] JSON configuration save and load
- [x] Basic 2D drawing API
- [x] PNG image loading through SDL2_image
- [x] Image resource management
- [x] Text rendering through SDL2_ttf
- [x] Keyboard input support (see current implementation)
- [x] Mouse input support (see current implementation)
- [ ] Improved error handling and resource cleanup
- [ ] Renderer optimization
- [ ] Cross-platform build and runtime verification

## 2. Planned Features

The following list is a roadmap, not a promise of scheduled releases.

### Rendering

- [ ] Sprite rendering improvements
- [ ] Texture scaling and positioning improvements
- [ ] Animation rendering

### Visual Novel Systems

- [ ] Dialogue system improvements
- [ ] Character management
- [ ] Background management
- [ ] Scene management
- [x] Audio system
- [ ] Save and load game progress

### Engine Improvements

- [ ] Cross-platform build verification
- [x](little bit) Improved configuration system
- [ ] Performance improvements
- [ ] API documentation expansion
- [x] Build-system setup (CMake)

## 3. Long-Term Goals

- Build a complete code-first Visual Novel Engine.
- Provide a simple and understandable C++ API.
- Support multiple platforms.
- Develop a flexible rendering and resource system.
- Make creating visual novels easier without hiding the underlying programming concepts.

## 4. Development Notes

### Rendering and resources

- Reorite currently uses SDL2 for window management and rendering.
- SDL2_image is used for image loading.
- SDL2_ttf is used for font rendering.
- Image resources should be loaded once and reused during rendering where practical.
- Resources that depend on the renderer should be released before renderer shutdown.
- Avoid destroying the same SDL resource more than once. Keep global resource pointers synchronized with resource destruction.

### Platform portability

- The helper message-box implementation uses SDL's `SDL_ShowSimpleMessageBox()` API instead of the Windows-specific MessageBox API.
- This removes that particular Windows API dependency.
- It does **not** prove that the complete engine builds or runs on Linux or macOS.
- Linux and macOS support remains unverified until the project is built and tested on those platforms.
- A portable build setup and platform-specific testing are still needed.

### Configuration

- Renderer configuration is handled through JSON.
- In the current initialization flow, configuration loading occurs before SDL initialization and window/renderer creation.
- Keep documentation synchronized with the actual initialization order whenever this behavior changes.

### Error handling and cleanup

- Error paths must not leave global `window` or `renderer` pointers referring to resources that have already been destroyed.
- Setting a local function parameter to `nullptr` does not clear a separate global pointer.
- Review every cleanup path for double-destruction and stale-pointer risks.
- Keep cleanup behavior consistent between normal shutdown and initialization failures.

### Code structure

- `src/` contains core engine components.
- `lib/` contains supporting modules.
- `image/` contains image-loading functionality.
- `fonts/` contains font functionality.
- `input/` contains keyboard and mouse input functionality.
- `Reorite.h` acts as the main public header.

## 5. Development Policy

- Keep the code readable and maintainable.
- Avoid unnecessary complexity.
- Test features before integrating them into the main repository.
- Keep documentation updated when APIs change.
- Prefer stable implementations over rushing new features.
- Do not mark a platform as supported until it has been built and tested there.

## 6. Version History

For the authoritative release notes, see [CHANGELOG.md](CHANGELOG.md).

| Version | Development notes |
|---|---|
| 0.0.5 | Initializer and JSON save/load |
| 0.0.6 | Additional initialization steps |
| 0.1.0 | Image loading and cleanup improvements |
| 0.1.1 | Added keyboard and mouse input (beta phase) |
| 0.1.2 | Added font rendering system |
| 0.1.3 | Changed error marks to warnings in selected areas |
| 0.1.4 | Replaced the Windows-specific message-box API with SDL's message-box API |
| 0.1.5 | Updated `Reorite::errorCleanup()` parameter names to avoid clashes with global names; cleanup pointer behavior still requires careful verification |
| X.X.X | For More Release/Alpha/Beta Builds See [CHANGELOG](CHANGELOG.md) |
---

**Reorite Engine**
