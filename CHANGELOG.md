# Reorite Engine Changelog

## Version 0.2.5 - FIXES
### **FIXED**
- Corrected [Documentation](./docs/) Related Things
- Corrected [DEPENDENCIES](DEPENDENCY.md)
- Corrected [DEVELOPMENT](DEVELOPMENT.md)

## Version 0.2.4 - Sound Effects
### **NEW**
- Added SFX Player & It's Documentation

### **FIXED**
- Audio `Unload()` Function

## Version 0.2.3 - Audio Player
### **NEW**
- Added Audio Player & It's Documentation

## Version 0.2.2 - VIDEO PLAYER
### **NEW**
- Removed Video Player from the Engine to make it a Other Repository to avoid Complex Source Code(Sorry to Say)

## Version 0.2.1 - VIDEO PLAYER
### **NEW**
- Added Engine Splash Screen. Can be modified with `Reorite::System::SplashVideoPath`(Path for File) or `Reorite::System::SplashScreen`(BOOL VAlue)
### **FIXED**
- Successfully Made Video Player Risk Free

## Version 0.2.0 - VIDEO PLAYER
### **NEW**
- Now the Engine is Trying to Use FFmpeg Backend to play Video & Audio
### ***NOTICE***
- FROM NOW ON DO NOT USE VS CODE DEBUGGER USE `CMakeList.txt` for COMPILING

## Version 0.1.9 - ERROR FOUNDER
### **NEW**
- Added LOG Files to better Understand where the Program Crashed

## Version 0.1.8 - PREPARING FOR FULL STABLE RELEASE
### **NEW**
- Made Character Class & Small Dialogue System with That
### **FIXED**
- Now `Reorite::Dialogue` can be used for Anyone, It's Font Renderer but with Better Handling just

## Version 0.1.7 - Visual Novel Features Update
### **NEW**
- Added 'Dialogue' System(BETA SYSTEM, Don't use Until a Documentation Made or Changelog Provide, or Memory Leak Can Happen😔)

## Version 0.1.6 - BUILDER
### **NEW**
- Added `CMakeLists.txt` to Compile Full Project.

### **FIXED**
- Added `Unload()` to `Load()` Function for Backup(No, It's not for Rendering :[ )
- Added Vsync State to `Reorite::Mouse::FuncExampleKeys()` for Backup

## Version 0.1.5 - PREPARING FOR FULL STABLE RELEASE
### **FIXED**
- Fix `Reorite::errorCleanup()` Function so It Dosen't Clash with Global Variables like Renderer & Window :)

## Version 0.1.4 - PREPARING FOR FULL STABLE RELEASE
### **NEW**
- Using SDL Message Box to Start Supporting Cross-Platform Support

## Version 0.1.3 - PREPARING FOR FULL STABLE RELEASE
### **FIXED**
- Change the Error mark to Warning in some Areas

## Version 0.1.2 - PREPARING FOR FULL STABLE RELEASE
- Added Font Rendering System

### **FIXED**
- Made a Destructor in Image System & Font Rendering System
- Make Documentation more Cleaner

## Version 0.1.1 - PREPARING FOR FULL STABLE RELEASE
- Added Keyboard Functions/Support(BETA PHASE)
- Added Moues Functions/Support(BETA PHASE)

## Version 0.1.0 - PREPARING FOR FULL STABLE RELEASE
- Add Image Loader
- Add External CleanUp Steps

## Version 0.0.6 - EARLY STARTUP REORITE ENGINE
- Added Some Initializer Steps

## Version 0.0.5
- Added Initializer
- Added JSON Save Load Support