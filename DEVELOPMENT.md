# Reorite Engine — Development Roadmap

This document tracks the current development status, ongoing work, planned features, and future goals of Reorite Engine.

> **Status:** Under Development
> **Label:** Making it Ready for Production Level
> **Current Version:** 0.1.0

## 1. Current Development

Features currently being developed or improved.

- [x] SDL2 Window Initialization
- [x] SDL2 Renderer Initialization
- [x] GPU / Software Renderer Selection
- [x] VSync Configuration
- [x] JSON Configuration Save & Load
- [x] Basic 2D Drawing API
- [x] PNG Image Loading
- [x] Image Resource Management
- [ ] Improved Error Handling
- [ ] Renderer Optimization

## 2. Planned Features

Features planned for future development.

### Rendering

- [ ] Sprite Rendering
- [ ] Texture Scaling and Positioning
- [ ] Animation Rendering

### Visual Novel Systems

- [ ] Dialogue System
- [ ] Character Management
- [ ] Background Management
- [ ] Scene Management
- [x] Text Rendering
- [ ] Audio System
- [ ] Save and Load Game Progress

### Engine Improvements

- [ ] Cross-Platform Support
- [ ] Improved Configuration System
- [ ] Performance Improvements
- [ ] API Documentation Expansion

## 3. Long-Term Goals

The following are broader project goals. They are not guaranteed features or scheduled releases.

- Build a complete code-first Visual Novel Engine.
- Provide a simple and understandable C++ API.
- Support multiple platforms.
- Develop a flexible rendering and resource system.
- Make creating visual novels easier without hiding the underlying programming concepts.

## 4. Development Notes

This section records important technical decisions, development observations, and problems that need attention.

### Rendering

- Reorite currently uses SDL2 for rendering.
- SDL2_image is used for image loading.
- Image resources should be loaded once and reused during rendering.
- Resource destruction must happen before renderer shutdown.
- Currently Only Support Windows Platform cause it uses `Windows.h` API Underlying

### Configuration

- Renderer configuration is handled through JSON.
- Window and renderer settings should ideally be loaded before creating the SDL window and renderer.

### Code Structure

- `src/` contains core engine components.
- `lib/` contains supporting modules.
- `Reorite.h` acts as the main public header.

## 5. Development Policy

- Keep the code readable and maintainable.
- Avoid unnecessary complexity.
- Test features before integrating them into the main repository.
- Keep documentation updated when APIs change.
- Prefer stable implementations over rushing new features.

## 6. Version History

| Version | Development Notes |
|---|---|
| 0.0.5 | Initializer and JSON Save/Load |
| 0.0.6 | Additional initialization steps |
| 0.1.0 | Image loading and cleanup improvements |
| 0.1.1 | Added Keyboard & Mouse Input(BETA PHASE) |
| 0.1.2 | Made Font Rendering System |
| 0.1.3 | Change Error Mark to Warning in some Areas |
| 0.1.4 | Used `SDL_SimpleMessageBox()` Function to Get Rid of `windows.h` for Cross Platform Support |
| 0.1.5 | Fix `Reorite::errorCleanup()` Function so It Dosen't Clash with Global Variables like Renderer & Window :) |

---

**Reorite Engine**  
