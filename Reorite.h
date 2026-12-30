/*
 *  _____   _____
 * |  __ \ / ____|
 * | |__) | (___
 * |  ___/ \___ \
 * |_|     |_____/
 *    PЯIYANSHU
 *    Copyright
 */

#pragma once

#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#endif

#include <SDL2/SDL.h>
#include <iostream>

// Input Files
#include "input/mouse.hpp"
#include "input/keyboard.hpp"

// Library Files
#include "lib/Audio.hpp"
#include "lib/SFX.hpp"
#include "lib/drawing.hpp"
#include "lib/saveload.hpp"

// Image Files
#include "image/loadimage.hpp"

// Source Files
#include "src/window.hpp"
#include "src/helper.hpp"

// font Files
#include "fonts/fonts.hpp"
#include "fonts/dialogue.hpp"

// Visual Novel Features File
#include "VN/Character.hpp"

namespace Reorite{
    class About{
    public:
        static void Engine(){ // About Engine
            std::cout << "\n========= Reorite Engine =========\n" << std::endl;
            std::cout << "\n- Code First Visual Novel Engine inspired" << std::endl;
            std::cout << "  from Ren'Py but written in C++ & SDL2" << std::endl;
            std::cout << "\n- Open Source with MIT Licensed" << std::endl;
            std::cout << "\n- Engine is using Other Libraries," << std::endl;
            std::cout << "  See them with 'Reorite::About::LibrariesUsed()'\n" << std::endl;
            std::cout << "\n- Engine Website: https://reorite.github.io/  \n" << std::endl;
        }
        static void License(){ // License that Engine is using
            std::cout << "\n\n\nMIT License"                                                                << std::endl;
            std::cout << "\n";
            std::cout << "Copyright (c) 2026 PRIYANSHU"                                                     << std::endl;
            std::cout << "\n";
            std::cout << "Permission is hereby granted, free of charge, to any person obtaining a copy"     << std::endl;
            std::cout << "of this software and associated documentation files (the 'Software'), to deal"    << std::endl;
            std::cout << "in the Software without restriction, including without limitation the rights"     << std::endl;
            std::cout << "to use, copy, modify, merge, publish, distribute, sublicense, and/or sell"        << std::endl;
            std::cout << "copies of the Software, and to permit persons to whom the Software is"            << std::endl;
            std::cout << "furnished to do so, subject to the following conditions:"                         << std::endl;
            std::cout << "\n";
            std::cout << "The above copyright notice and this permission notice shall be included in all"   << std::endl;
            std::cout << "copies or substantial portions of the Software."                                  << std::endl;
            std::cout << '\n';
            std::cout << "THE SOFTWARE IS PROVIDED 'AS IS', WITHOUT WARRANTY OF ANY KIND, EXPRESS OR"       << std::endl;
            std::cout << "IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,"         << std::endl;
            std::cout << "FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE"      << std::endl;
            std::cout << "AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER"           << std::endl;
            std::cout << "LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,"    << std::endl;
            std::cout << "OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE"    << std::endl;
            std::cout << "SOFTWARE.\n\n\n"                                                                  << std::endl;
        }

        static void LibrariesUsed(){ // Show Libraries used & their Licenses
            std::cout << "\n" << std::endl;
            std::cout << "Reorite : MIT License" << std::endl;
            std::cout << "SDL2 : zlib License" << std::endl;
            std::cout << "SDL_image : zlib License" << std::endl;
            std::cout << "SDL_ttf : zlip License" << std::endl;
            std::cout << "SDL_mizer : zlib License" << std::endl;
            std::cout << "nlohmann/json : MIT License" << std::endl;
            std::cout << "FFmpeg(Internally): LGPL-v3 or later License" << std::endl;
            std::cout << "\n" << std::endl;
        }
    };
}
