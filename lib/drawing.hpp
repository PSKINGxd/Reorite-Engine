#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <cmath>
#include "src/helper.hpp"

namespace Reorite2D{
    class Draw{ /* List of Drawing Tools for Renderer */
    private:
        static void ApplyColor(){
            if(!renderer) return;

            SDL_SetRenderDrawColor(renderer, SDL_clamp(Reorite::MainRectColor::colorR, 0, 255), SDL_clamp(Reorite::MainRectColor::colorG, 0, 255), SDL_clamp(Reorite::MainRectColor::colorB, 0, 255), SDL_clamp(Reorite::MainRectColor::Alpha, 0, 255));
        }

    public:
        static void Point(int x, int y){
            ApplyColor();
            if(renderer) SDL_RenderDrawPoint(renderer, x, y);
        }

        static void Line(int x1, int y1, int x2, int y2){
            ApplyColor();
            if(renderer) SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
        }

        static void HorizontalLine(int x, int y, int width){
            if(width <= 0) return;
            Line(x, y, x + width - 1, y);
        }

        static void VerticalLine(int x, int y, int height){
            if(height <= 0) return;
            Line(x, y, x, y + height - 1);
        }

        static void Rectangle(int x, int y, int w, int h){
            if(!renderer || w <= 0 || h <= 0) return;

            ApplyColor();

            SDL_Rect rex = {x, y, w, h};
            SDL_RenderFillRect(renderer, &rex);
        }

        static void RectangleBound(int x, int y, int w, int h){
            if(!renderer || w <= 0 || h <= 0) return;

            ApplyColor();

            SDL_Rect rex = {x, y, w, h};
            SDL_RenderDrawRect(renderer, &rex);
        }

        static void Circle(int x, int y, int radius){
            if(!renderer || radius <= 0) return;

            ApplyColor();

            int px = radius;
            int py = 0;
            int decision = 1 - radius;

            while(px >= py){
                SDL_RenderDrawPoint(renderer, x + px, y + py);
                SDL_RenderDrawPoint(renderer, x + py, y + px);
                SDL_RenderDrawPoint(renderer, x - py, y + px);
                SDL_RenderDrawPoint(renderer, x - px, y + py);
                SDL_RenderDrawPoint(renderer, x - px, y - py);
                SDL_RenderDrawPoint(renderer, x - py, y - px);
                SDL_RenderDrawPoint(renderer, x + py, y - px);
                SDL_RenderDrawPoint(renderer, x + px, y - py);

                py++;

                if(decision <= 0){
                    decision += 2 * py + 1;
                }else{
                    px--;
                    decision += 2 * (py - px) + 1;
                }
            }
        }

        static void FilledCircle(int x, int y, int radius){
            if(!renderer || radius <= 0) return;

            ApplyColor();

            for(int py = -radius; py <= radius; py++){
                int halfWidth = static_cast<int>(std::sqrt(static_cast<double>(radius) * radius - static_cast<double>(py) * py));

                SDL_RenderDrawLine(renderer, x - halfWidth, y + py,x + halfWidth, y + py);
            }
        }
    };
}
