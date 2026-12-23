#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include "src/helper.hpp"
#include "src/window.hpp"

namespace Reorite{
    class Keyboard{  /* List of Keyboard Functions, Can be edited at `input/keyboard.hpp`*/
    public:
        static void FuncExampleKeys(){
            if(e.type == SDL_KEYDOWN){
                switch(e.key.keysym.sym){
                    case SDLK_w:
                        Reorite::Color::colorR = 255;
                        Reorite::Color::colorG = 255;
                        Reorite::Color::colorB = 255;
                        break;
                    case SDLK_a:
                        Reorite::Color::colorR = 255;
                        Reorite::Color::colorG = 0;
                        Reorite::Color::colorB = 0;
                        break;
                    case SDLK_s:
                        Reorite::Color::colorR = 0;
                        Reorite::Color::colorG = 0;
                        Reorite::Color::colorB = 255;
                        break;
                    case SDLK_d:
                        Reorite::Color::colorR = 0;
                        Reorite::Color::colorG = 255;
                        Reorite::Color::colorB = 0;
                        break;
                }
            }
        }

        static void SpacePressed(){
            if(e.type == SDL_KEYDOWN){
                switch (e.key.keysym.sym){
                case SDLK_SPACE:
                    
                    break;
                }
            }
        }
    };
}