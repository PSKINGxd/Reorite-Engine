#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "src/helper.hpp"

namespace ReoriteText{
    class Dialogue{
    private:
        SDL_Surface* surface = nullptr;
        SDL_Texture* tex = nullptr;
        TTF_Font* font = nullptr;
        public:
        SDL_Color Color = {255, 255, 255, 255};
        bool Load(const char* file, int size){ /* Load Font from Given File & Size of the Font(INT)*/
            Unload();

            font = TTF_OpenFont(file, size);
            if(!font){
                ReoriteLog::warning("[DIALOGUE SYSTEM] Cannot Load Font");
                Reorite::msgBoxA(TTF_GetError());
                return false;
            }

            return true;
        }
        void SetText(const char* text){ /* Set the Text of the Font */
            if(!text||!font) return;
            if(tex){
                SDL_DestroyTexture(tex);
                tex = nullptr;
            }

            surface = TTF_RenderText_Blended(font, text, Color);
            if(!surface){
                ReoriteLog::warning("[DIALOGUE SYSTEM] Cannot Create Surface");
                Reorite::msgBoxA(TTF_GetError());
                return;
            }

            tex = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_FreeSurface(surface);
            surface = nullptr;
            if(!tex){
                ReoriteLog::warning("[DIALOGUE SYSTEM] Cannot Create Texture from Surface");
                Reorite::msgBoxA(SDL_GetError());
                return;
            }
        }

        void Draw(int x, int y){ /* Draw the Font on the Screen */
            if(!tex) return;

            int W, H;

            SDL_QueryTexture(tex, nullptr, nullptr, &W, &H);

            SDL_Rect destination = {x, y, W, H};

            SDL_RenderCopy(renderer, tex, nullptr, &destination);
        }

        void Unload(){ /* Unload Text & Clear All the Used Resources */
            if(font){
                TTF_CloseFont(font);
                font = nullptr;
            };
            if(surface){
                SDL_FreeSurface(surface);
                surface = nullptr;
            }
            if(tex){
                SDL_DestroyTexture(tex);
                tex = nullptr;
            }
        }

        ~Dialogue(){
            Unload();
        }
    };
}