#pragma once

#include <SDL2/SDL.h>

#include "src/helper.hpp"
#include "src/window.hpp"

namespace Reorite{
    class Mouse{ /* List of Mouse Functions. Cant be editted at 'input/mouse.hpp` */
    public:
        static void FuncExampleKeys(){
            if(e.type == SDL_MOUSEBUTTONDOWN){
                if(e.button.button == SDL_BUTTON_LEFT){
                    Reorite::Color::colorR = 255;
                    Reorite::Color::colorG = 0;
                    Reorite::Color::colorB = 0;
                    Reorite::System::Vsync = false;
                    if(SDL_RenderSetVSync(renderer, Reorite::System::Vsync) < 0){
                        SDL_Log("Cannot Configure Vsync: %s", SDL_GetError());
                    }

                    SDL_Log("Mouse Left Clicked");
                }
                if(e.button.button == SDL_BUTTON_RIGHT){
                    Reorite::System::Vsync = true;
                    if(!SDL_RenderSetVSync(renderer, Reorite::System::Vsync) < 0){
                        SDL_Log("Cannot Configure Vsync: %s", SDL_GetError());
                    }
                    SDL_Log("Mouse Right Clicked");
                    Reorite::Color::colorR = 0;
                    Reorite::Color::colorG = 255;
                    Reorite::Color::colorB = 0;
                }
            }
        }

        static void GetMousePosition(int& mouseX, int& mouseY){
            SDL_GetMouseState(&mouseX, &mouseY);
            ReoriteLog::info("X: " + std::to_string(mouseX) + " Y: " + std::to_string(mouseY));
        }
    };
}