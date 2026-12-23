#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "src/helper.hpp"

namespace ReoriteText{
    class Font{
    private:
        TTF_Font* font = nullptr;
        SDL_Texture* fontTex = nullptr;
        SDL_Surface* surface = nullptr;
    public:
        SDL_Color color = {255, 255, 255, 255}; /* Configure Font Color */
        bool Load(const char* FontFilePath, int size, const char* text){ /* Load Font. Configure Size. Write Text (SHOULD CLEAN WITH `Cleanup`)*/
            Cleanup(); //Resource Leak Handler(JUST FOR NOW😎)

            font = TTF_OpenFont(FontFilePath, size);
            if(!font){
                ReoriteLog::warning("Cannot Load Font");
                Reorite::msgBoxA(TTF_GetError(), EngWARNING);
                return false;
            }

            surface = TTF_RenderText_Blended(font, text, color);
            if(!surface){
                ReoriteLog::warning("Cannot Load Surface");
                Reorite::msgBoxA(SDL_GetError(), EngWARNING);
                return false;
            }

            fontTex = SDL_CreateTextureFromSurface(renderer, surface);
            if(!fontTex){
                ReoriteLog::warning("Cannot Create Texture of Font");
                SDL_FreeSurface(surface);
                surface = nullptr;
                return false;
            }
            SDL_FreeSurface(surface);
            surface = nullptr;

            return true;
        }
        void Draw(int x, int y){ /* Draw text with Given Size in Rendering Loop */
            if(!fontTex) return;

            int textW, textH;

            SDL_QueryTexture(fontTex, nullptr, nullptr, &textW, &textH);

            SDL_Rect destination = {x, y, textW, textH};

            SDL_RenderCopy(renderer, fontTex, nullptr, &destination);
        }

        void Cleanup(){ /* Clean Resource Used by the Font/`Load()` Function */
            if(fontTex){
                SDL_DestroyTexture(fontTex);
                fontTex = nullptr;
            }
            if(surface){
                SDL_FreeSurface(surface);
                surface = nullptr;
            }
            if(font){ 
                TTF_CloseFont(font);
                font = nullptr;
            }
        }

        ~Font(){ /* Destructor */
            Cleanup();
        }
    };
}