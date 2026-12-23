#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>

#include "src/helper.hpp"

namespace Reorite{
    namespace Image{ /* Load Image from Path to Screen */
        class Texture{
        private:
            SDL_Surface* image = nullptr;
            SDL_Texture* tex = nullptr;
            int& width = Reorite::Window::width;
            int& height= Reorite::Window::height;
        public:
            void Load(const char* path){ /* Load Image from the Given Path. Should not be Loaded Twice either Memory Leak Can Happen */
                Unload();

                image = IMG_Load(path);
                if(!image){
                    ReoriteLog::warning("Cannot Load Image");
                    Reorite::msgBoxA(IMG_GetError(), EngWARNING);
                    return;
                }

                tex = SDL_CreateTextureFromSurface(renderer, image);
                SDL_FreeSurface(image);
                if(!tex){
                    ReoriteLog::warning("Cannot Create Texture");
                    Reorite::msgBoxA(SDL_GetError(), EngWARNING);
                }
            }

            void Draw(int x, int y){ /* Draw Image. ONLY DO IT WHEN IMAGE IS LOADED!!*/
                if(!tex || !renderer) return;

                SDL_Rect destination = {x, y, width, height};

                SDL_RenderCopy(renderer, tex, nullptr, &destination);
            }

            void Draw(int x, int y, int w, int h){ /* Draw Image. ONLY DO IT WHEN IMAGE IS LOADED!!*/
                if(!tex || !renderer) return;

                SDL_Rect destination = {x, y, w, h};

                SDL_RenderCopy(renderer, tex, nullptr, &destination);
            }

            void Unload(){ /* Unload Image & Clean Memory */
                if(tex) SDL_DestroyTexture(tex);
                tex = nullptr;
            }

            ~Texture(){
                Unload();
            }
        };
    }
}