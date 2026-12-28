#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "src/helper.hpp"

namespace Reorite::Audio{
    class SFX{
    private:
        Mix_Chunk* sfx = nullptr;
    public:
        void Load(const char* wavfilepath){
            Unload();

            sfx = Mix_LoadWAV(wavfilepath);
            if(!sfx){
                Reorite::msgBoxA(Mix_GetError());
                return;
            }
        }

        void Play(int loops){
            if(!sfx) return;
            Mix_PlayChannel(-1, sfx, loops);
        }

        void Unload(){
            if(sfx){
                Mix_FreeChunk(sfx);
                sfx = nullptr;
            }
        }

        ~SFX(){
            Unload();
        }
    };
}