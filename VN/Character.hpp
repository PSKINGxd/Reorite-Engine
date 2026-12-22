#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "fonts/dialogue.hpp"

#include "src/helper.hpp"

namespace ReoriteVN{
    class Character{
    private:
        ReoriteText::Dialogue character;
        ReoriteText::Dialogue characterSay;
        const char*& name;
        int& size;
        const char*& file;
    public:
        inline static const char* FontFilePath;
        SDL_Color CharacterNameColor = {255, 255, 255, 255};

        void Define(const char* CharacterName, const char* FontFile = FontFilePath, int FontSize = 12){
            name = CharacterName;
            file = FontFile;
            size = FontSize;
            characterSay.Load(file, size);
            characterSay.Color = CharacterNameColor;
        }

        void Say(const char* text){
            character.SetText(name);
            character.Draw(40, 300);
        }

        void Unload(){
            character.Unload();
            characterSay.Unload();
        }

        ~Character(){
            Unload();
        }
    };
}