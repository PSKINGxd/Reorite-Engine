#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "fonts/dialogue.hpp"

#include "src/helper.hpp"

namespace ReoriteVN{
    class Character{
    private:
        ReoriteText::Dialogue characterName;
        ReoriteText::Dialogue characterSay;
        const char* name = nullptr;
        int size = 12;
        const char* file = nullptr;
    public:
        inline static const char* FontFilePath = nullptr;
        SDL_Color CharacterNameColor = {255, 255, 255, 255};

        bool Define(const char* CharacterName, const char* FontFile = FontFilePath, int FontSize = 12){
            if(!CharacterName||!FontFile||FontSize <= 0) return false;

            name = CharacterName;
            file = FontFile;
            size = FontSize;
            if(!characterSay.Load(file, size)) return false;

            characterSay.Color = CharacterNameColor;
            if(!characterName.Load(FontFile, FontSize*2)) return false;
            characterName.SetText(name);

            return true;
        }

        bool SetDialogue(const char* text){
            if(!text||!name) return false;
            characterSay.SetText(text);
            return true;
        }

        void Say(){
            if(!name) return;

            int SW, SH;

            SDL_GetRendererOutputSize(renderer, &SW, &SH);

            int DY = SH - 100;

            characterName.Draw(40, DY - 35);
            characterSay.Draw(50, DY);
        }

        void Unload(){
            characterName.Unload();
            characterSay.Unload();
        }

        ~Character(){
            Unload();
        }
    };
}