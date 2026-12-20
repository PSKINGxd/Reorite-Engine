#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <windows.h>
#include <string>

#define ERROR MB_ICONERROR
#define EXCLAMATION MB_ICONEXCLAMATION
#define ICONOK MB_ICONOK
#define WARNING MB_ICONWARNING
#define INFO MB_ICONINFORMATION

inline static LPCSTR Lname = "Reorite Backend"; // LPCSTR String Renderer Name

inline static SDL_Window* window = nullptr;
inline static SDL_Renderer* renderer = nullptr;

namespace Reorite{ /* Gives Useful Reorite Engine Functions */
    static void msgBoxA(LPCSTR msg = "ERROR", UINT type = MB_ICONERROR){ /* Message Box, For Windows OS */
        MessageBoxA(NULL, msg, Lname, type);
    }

    static void errorCleanup(LPCSTR msg, SDL_Window* window = nullptr, SDL_Renderer* renderer = nullptr, bool termination = true){/* Error CleanUp, If Error Found or in any condition where error can be fount run this there with the given parameters to clean memory & return*/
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