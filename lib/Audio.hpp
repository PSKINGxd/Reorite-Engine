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

        static void MusicSupport(){
            int mixersuc = Mix_Init(AudioFlags);
            if(mixersuc & MIX_INIT_MP3){
                ReoriteLog::info("MP3 Supported", true, false);
            } else{
                ReoriteLog::warning("MP3 Not Supported");
            } if(mixersuc & MIX_INIT_OGG){
                ReoriteLog::info("OGG Supported", false, false);
            } else{
                ReoriteLog::warning("OGG Not Supported");
            } if(mixersuc & MIX_INIT_FLAC){
                ReoriteLog::info("FLAC Supported", false, false);
            } else{
                ReoriteLog::warning("FLAC Not Supported");
            } if(mixersuc & MIX_INIT_WAVPACK){
                ReoriteLog::info("WAVPACK Supported", false, true);
            } else{
                ReoriteLog::warning("WAVPACK Not Supported");
            }
        }
        static void HardwareMusicSupport(){
            int frequency, channel;
            Uint16 format;
            if(Mix_QuerySpec(&frequency, &format, &channel)){
                ReoriteLog::ok("Frequency: " + std::to_string(frequency) + " Hz", true, false);
                ReoriteLog::ok("Channel: " + std::to_string(channel), false, false);
                ReoriteLog::ok("Format: 0x" + std::to_string(format), false, true);
            }
        }
        static void HardwareMusicSupport(std::ofstream &log){
            int frequency, channel;
            Uint16 format;
            if(Mix_QuerySpec(&frequency, &format, &channel)){
                ReoriteLog::ok(log, "Frequency: " + std::to_string(frequency) + " Hz", true, false);
                ReoriteLog::ok(log, "Channel: " + std::to_string(channel), false, false);
                ReoriteLog::ok(log, "Format: 0x" + std::to_string(format), false, true);
            } else{
                ReoriteLog::warning(log, "Device not Opened");
            }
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
