#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <string>

#define EngERROR SDL_MESSAGEBOX_ERROR
#define EngWARNING SDL_MESSAGEBOX_WARNING
#define EngINFO SDL_MESSAGEBOX_INFORMATION

inline static const char* Lname = "Reorite Backend"; // char* Renderer Name

inline static SDL_Window* window = nullptr;
inline static SDL_Renderer* renderer = nullptr;

namespace Reorite{ /* Gives Useful Reorite Engine Functions */
    static void msgBoxA(const char* msg = "ERROR", SDL_MessageBoxFlags type = EngERROR){ /* Message Box, For Windows OS */
        SDL_ShowSimpleMessageBox(type, Lname, msg, window);
    }

    static void errorCleanup(const char* msg, SDL_Window* window = nullptr, SDL_Renderer* renderer = nullptr, bool termination = true){/* Error CleanUp, If Error Found or in any condition where error can be fount run this there with the given parameters to clean memory & return*/
        msgBoxA(msg);
        if(renderer) SDL_DestroyRenderer(renderer);
        if(window) SDL_DestroyWindow(window);

        renderer = nullptr;
        window = nullptr;
        if(termination){ 
            TTF_Quit();
            IMG_Quit();
            SDL_Quit();
        };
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
    class System{ /* System Level Configuration */
    public:
        inline static bool Vsync = true;
        inline static bool GPU = false;
    };
}