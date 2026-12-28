#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "src/helper.hpp"

namespace Reorite::Audio{
    class Music{
    public:
        static void Stop(){
            Mix_HaltMusic();
        }

        static void Pause(){
            Mix_PauseMusic();
        }

        static void Resume(){
            Mix_ResumeMusic();
        }

        static void Volume(int volume){
            Mix_VolumeMusic(volume);
        }
    
    private:
        Mix_Music* music = nullptr;

    public:
        bool Load(const char* filepath){
            Unload();

            music = Mix_LoadMUS(filepath);
            if(!music){
                Reorite::msgBoxA(Mix_GetError());
                return false;
            }

            return true;
        }

        void Play(int loops = -1){
            if(!music) return;
            Mix_PlayMusic(music, loops);
        }

        void Unload(){
            if(music){
                Mix_FreeMusic(music);
                music = nullptr;
            }
        }

        ~Music(){
            Unload();
        }
    };
}
