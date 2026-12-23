/*
 _____   _____ 
|  __ \ / ____|
| |__) | (___  
|  ___/ \___ \ 
|_|     |_____/
Vibe Coded Notice
- This file is Vibe Coded!! :(
- Also Not Recommended to use Right Now!!
*/


#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <string>

#include "src/helper.hpp"

namespace ReoriteVN {

    // Character Information
    class CharacterInfo { /* Don't Use Right Now */
    private:
        std::string name;
        std::string fontFile;
        int fontSize = 12;

    public:
        SDL_Color NameColor = {255, 255, 255, 255};

        bool Define(const char* CharacterName, const char* FontFile, int FontSize = 12) {
            if (!CharacterName || !FontFile || FontSize <= 0)
                return false;

            name = CharacterName;
            fontFile = FontFile;
            fontSize = FontSize;

            return true;
        }

        const char* GetName() const {
            return name.c_str();
        }

        const char* GetFontFile() const {
            return fontFile.c_str();
        }

        int GetFontSize() const {
            return fontSize;
        }
    };


    // Dialogue System
    class DialogueSystem { /* Don't Use Right Now(DEV BUILD)*/
    private:
        TTF_Font* font = nullptr;
        SDL_Surface* surface = nullptr;
        SDL_Texture* texture = nullptr;

        std::string currentMessage;
        std::string currentSpeaker;

        SDL_Color textColor = {255, 255, 255, 255};

        void ClearTexture() {
            if (texture) {
                SDL_DestroyTexture(texture);
                texture = nullptr;
            }

            if (surface) {
                SDL_FreeSurface(surface);
                surface = nullptr;
            }
        }

    public:

        bool Set(CharacterInfo& character, const char* message) {
            if (!message)
                return false;

            if (!font ||
                currentSpeaker != character.GetName() ||
                font == nullptr) {

                if (font) {
                    TTF_CloseFont(font);
                    font = nullptr;
                }

                font = TTF_OpenFont(
                    character.GetFontFile(),
                    character.GetFontSize()
                );

                if (!font)
                    return false;
            }

            ClearTexture();

            currentSpeaker = character.GetName();
            currentMessage = message;
            textColor = character.NameColor;

            surface = TTF_RenderUTF8_Blended(
                font,
                currentMessage.c_str(),
                textColor
            );

            if (!surface)
                return false;

            texture = SDL_CreateTextureFromSurface(renderer, surface);

            SDL_FreeSurface(surface);
            surface = nullptr;

            return texture != nullptr;
        }

        void Draw() {
            if (!texture)
                return;

            int screenW = 0;
            int screenH = 0;

            SDL_GetRendererOutputSize(renderer, &screenW, &screenH);

            int textW = 0;
            int textH = 0;

            SDL_QueryTexture(texture, nullptr, nullptr, &textW, &textH);

            SDL_Rect destination = {
                50,
                screenH - 100,
                textW,
                textH
            };

            SDL_RenderCopy(renderer, texture, nullptr, &destination);
        }

        void Unload() {
            ClearTexture();

            if (font) {
                TTF_CloseFont(font);
                font = nullptr;
            }

            currentMessage.clear();
            currentSpeaker.clear();
        }

        ~DialogueSystem() {
            Unload();
        }

        DialogueSystem() = default;

        DialogueSystem(const DialogueSystem&) = delete;
        DialogueSystem& operator=(const DialogueSystem&) = delete;
    };

}
