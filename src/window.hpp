#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <string>

#include "helper.hpp"
#include "lib/initializer.hpp"
#include "lib/saveload.hpp"
#include "lib/Audio.hpp"
#include "image/loadimage.hpp"
namespace Reorite::Splash{
    static bool Show();
}

inline SDL_Event e;

namespace Reorite{
    class Start : private ReoriteInit{
    private:
        static bool INIT(bool& loadConfig, bool& saveConfig){
            bool REOINIT = ReoriteInit::Initializer();
            if(!REOINIT){
                Reorite::msgBoxA("Initialization Process Failed");
                return REOINIT;
            }
            std::ofstream hisen("Reorite/Engine Backend Init.log");
            hisen << std::unitbuf;

            ReoriteLog::start(hisen, "Internal Initialization Step Passed");
            
            if(loadConfig) ReoriteSaveLoad::Load();
            if(saveConfig) ReoriteSaveLoad::Save();

            SDL_SetMainReady();
            ReoriteLog::start(hisen, "Starting SDL Init");

            if(SDL_Init(SDL_INIT_VIDEO) != 0){
                ReoriteLog::error(hisen, "SDL Init Failed");
                hisen.close();

                Reorite::msgBoxA(SDL_GetError());
                return false;
            }
            ReoriteLog::ok(hisen, "SDL Init Passed");

            Reorite::Image::ImageSupport();
            
            ReoriteLog::start("Starting IMG(SDL_image) Init");
            if((IMG_Init(imageFlags) & imageFlags) != imageFlags){
                ReoriteLog::error(hisen, "IMG Init Failed");
                hisen.close();

                Reorite::errorCleanup(IMG_GetError());
                return false;
            }
            ReoriteLog::ok(hisen, "IMG Init Passed");

            ReoriteLog::start(hisen, "Starting TTF Init");
            if(TTF_Init() == -1){
                ReoriteLog::error(hisen, "TTF Init Failed");
                hisen.close();

                Reorite::errorCleanup(TTF_GetError());
                return false;
            }

            ReoriteLog::ok(hisen, "TTF Loading Successful");

            ReoriteLog::start(hisen, "Starting MIXER Init");

            Reorite::Audio::Music::MusicSupport();

            if((Mix_Init(AudioFlags) & AudioFlags) != AudioFlags){
                ReoriteLog::error(hisen, "Mix Init Failed");
                hisen.close();

                Reorite::errorCleanup(Mix_GetError());
                return false;
            }
            if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0){
                ReoriteLog::error(hisen, "Mix OpenAudio Failed");
                hisen.close();

                Reorite::errorCleanup(Mix_GetError());
                return false;
            }
            ReoriteLog::ok(hisen, "MIXER INIT Successful");

            Reorite::Audio::Music::HardwareMusicSupport(hisen);

            hisen.close();

            return true;
        }
    public:
        static bool Init(bool saveConfig = true, bool loadConfig = false){ /* Initialize All Functions & Return True if init successes! */
            if(!Reorite::Start::INIT(loadConfig, saveConfig)){
                return false;
            }

            std::ofstream hisen("Reorite/Renderer.log");
            hisen << std::unitbuf;

            ReoriteLog::start(hisen, "Window Creation: Start");
            window = SDL_CreateWindow(Reorite::Window::name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Reorite::Window::width, Reorite::Window::height, SDL_WINDOW_SHOWN);
            if(!window){
                ReoriteLog::error(hisen, "Window Creation: Failed");
                hisen.close();

                Reorite::errorCleanup(SDL_GetError());
                return false;
            }

            ReoriteLog::info(hisen, "Using Name: " + Reorite::Window::name, true, false);
            ReoriteLog::info(hisen, "Using Width: " + std::to_string(Reorite::Window::width), false, false);
            ReoriteLog::info(hisen, "Using Height: " + std::to_string(Reorite::Window::height), false, true);

            ReoriteLog::ok(hisen, "Window Creation: Successful");

            ReoriteLog::start(hisen, "Starting Renderer");
            renderer = SDL_CreateRenderer(window, -1, (Reorite::System::renderer == Reorite::System::RendererType::Accelerated ? SDL_RENDERER_ACCELERATED : SDL_RENDERER_SOFTWARE)| (Reorite::System::Vsync ? SDL_RENDERER_PRESENTVSYNC : 0));
            if(!renderer){
                ReoriteLog::error(hisen, "Renderer Failed");
                hisen.close();

                Reorite::errorCleanup(SDL_GetError());
                return false;
            }

            const char* rendererN = (Reorite::System::renderer == Reorite::System::RendererType::Accelerated) ? "GPU" : "CPU";
            ReoriteLog::info(hisen, "Using Vsync?: " + std::string(Reorite::System::Vsync ? "True" : "False"), true, false);
            ReoriteLog::info(hisen, "Using GPU?: " + std::string(rendererN), false, true);

            ReoriteLog::ok(hisen, "Renderer Passed");

            hisen.close();

            if(Reorite::System::SplashScreen){ 
                if(!Reorite::Splash::Show()){
                    std::cerr << "[Reorite Splash] Playback Failed." << std::endl;
                };
            }

            return true;
        }
    };

    static void cleanup(){ /* Standard Cleanup, If you have Condition where Code can error or return false use `Reorite::errorCleanup()` function */
        Mix_HaltMusic();
        Mix_CloseAudio();
        Mix_Quit();

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        renderer =nullptr;
        window = nullptr;
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
    }

    static bool Running(){ // Main Running Loop
        while(SDL_PollEvent(&e)) if(e.type == SDL_QUIT) return false;

        return true;
    }

    static void Update(){ // Update Window(SHOULD BE IN RENDERING LOOP!)
        // Clamp Color
        Reorite::Color::colorR = SDL_clamp(Reorite::Color::colorR, 0, 255);
        Reorite::Color::colorG = SDL_clamp(Reorite::Color::colorG, 0, 255);
        Reorite::Color::colorB = SDL_clamp(Reorite::Color::colorB, 0, 255);
        Reorite::Color::Alpha  = SDL_clamp(Reorite::Color::Alpha, 0, 255);
        SDL_SetRenderDrawColor(renderer, Reorite::Color::colorR, Reorite::Color::colorG, Reorite::Color::colorB, Reorite::Color::Alpha);
        SDL_RenderClear(renderer);
    }
    static void Render(){ /* Render Window(SHOULD BE IN RENDERING LOOP!) */
        SDL_RenderPresent(renderer);
    }
}

#include "lib/Splash.hpp"