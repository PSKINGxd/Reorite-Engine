#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "fonts/dialogue.hpp"

#include "src/helper.hpp"

namespace ReoriteVN{
    class Character{
    private:
        ReoriteText::Dialogue character;
        const char* name;
        int size;
        const char* file;
    public:
        inline static const char* FontFilePath;
        SDL_Color CharacterNameColor = {255, 255, 255, 255};

        void Define(const char* CharacterName, const char* FontFile = FontFilePath, int FontSize = 12){
            name = CharacterName;
            file = FontFile;
            size = FontSize;
            character.Load(file, size);
            character.Color = CharacterNameColor;
        }

        void Say(const char* text){
            character.SetText(text);
            character.Draw(40, 300);
        }

        void Unload(){
            character.Unload();
        }
    };
}