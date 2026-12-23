#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "fonts/dialogue.hpp"

#include "src/helper.hpp"

namespace ReoriteVN{
    class Character{ /* Class with Character Functions */
    protected:
        ReoriteText::Dialogue characterName;
        ReoriteText::Dialogue characterSay;
        const char* name = nullptr;
        int size = 12;
        const char* file = nullptr;
    public:
        inline static const char* FontFilePath = nullptr;
        SDL_Color CharacterNameColor = {255, 255, 255, 255};

        int GetFontSize(){
            return size;
        }

        bool Define(const char* CharacterName, const char* FontFile = FontFilePath, int FontSize = 12){ /* Define Character, Name, FontFile & Fone Size */
            if(!CharacterName||!FontFile||FontSize <= 0) return false;
            if(FontSize > 16) FontSize = 16;

            name = CharacterName;
            file = FontFile;
            size = FontSize;
            if(!characterSay.Load(file, size)) return false;

            characterName.Color = CharacterNameColor;
            if(!characterName.Load(FontFile, FontSize*2)) return false;
            characterName.SetText(name);

            return true;
        }

        void Say(const char* text){ /* Say(In the Rendering Loop) */
            if(!name||!text) return;

            int SW, SH;

            SDL_GetRendererOutputSize(renderer, &SW, &SH);

            int DY = SH - 100;

            characterSay.SetText(text);

            characterName.Draw(40, DY - 35);
            characterSay.Draw(50, DY);
        }

        void Unload(){ /* Unload Character Used Resources*/
            characterName.Unload();
            characterSay.Unload();
        }

        ~Character(){
            Unload();
        }
    };
}