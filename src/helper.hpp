#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <filesystem>
#include <string>
#include "LOG.hpp"

#define EngERROR SDL_MESSAGEBOX_ERROR
#define EngWARNING SDL_MESSAGEBOX_WARNING
#define EngINFO SDL_MESSAGEBOX_INFORMATION

inline static const char* Lname = "Reorite Backend"; // char* Renderer Name

inline static SDL_Window* window = nullptr;
inline static SDL_Renderer* renderer = nullptr;

inline int imageFlags = IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_WEBP;                   
inline int AudioFlags = MIX_INIT_MP3 | MIX_INIT_OGG | MIX_INIT_FLAC | MIX_INIT_WAVPACK;

namespace Reorite{ /* Gives Useful Reorite Engine Functions */
    static void msgBoxA(const char* msg = "ERROR", SDL_MessageBoxFlags type = EngERROR){ /* Message Box */
        SDL_ShowSimpleMessageBox(type, Lname, msg, window);
    }

    static void errorCleanup(const char* msg, bool termination = true){
        msgBoxA(msg);

        if(renderer){
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }

        if(window){
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        if(termination){
            Mix_HaltMusic();
            Mix_CloseAudio();
            Mix_Quit();

            TTF_Quit();
            IMG_Quit();
            SDL_Quit();
        }
    }

    class Color{ /* Main Colors for Window */
    public:
        inline static int colorR = 0;
        inline static int colorG = 0;
        inline static int colorB = 0;
        inline static int Alpha  = 255;
    };

    class MainRectColor{ /* Main Rectangle Colors */
    public:
        inline static int colorR = 0;
        inline static int colorG = 0;
        inline static int colorB = 0;
        inline static int Alpha  = 255;
    };

    class Window{ /* Window Modification(SHOULD CONFIGURE BEFORE INITIALIZATION!!) */
    public:
        inline static std::string name = "Reorite Engine";
        inline static int width = 800;
        inline static int height = 600;
    };
    namespace System{ /* System Level Configuration */
        bool SplashScreen = true; // Splash Screen Config
        inline const char* SplashVideoPath = "docs\\Videos\\InternalEngineSplashScreen.mp4"; // Video displayed when the engine starts
        bool Vsync = false;
        enum class RendererType{
            Software,
            Accelerated
        };

        inline static RendererType renderer = RendererType::Software;
    };
}

namespace Reorite::System{
    static bool CreateDirectories(std::string PATH){
        std::error_code ec;
        std::filesystem::create_directories(PATH, ec);
        if(ec){
            std::string ER = ec.message();
            ReoriteLog::error(ec.message());
            Reorite::msgBoxA(ER.c_str(), EngWARNING);
            return false;
        }

        return true;
    }
}