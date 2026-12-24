/*
PS VIBE CODE NOTICE
This File is Vibe Coded
cause Developer dosen't know
how to program for Video Splash
Screen

Thank You
*/

#pragma once

#include "VN/Video.hpp"
#include "src/window.hpp"
#include "src/helper.hpp"

// Reorite engine startup splash-screen configuration.
namespace Reorite {

    namespace System {
        // Set this to false to skip the engine splash screen.
        inline bool SplashScreen = true;
    }

    namespace Splash {

        // Change this path to your Manim-rendered intro video.
        inline const char* VideoPath = Reorite::System::SplashVideoPath;

        // Play the splash video before starting the game's main loop.
        inline bool Show()
        {
            if (!System::SplashScreen)
                return true;

            ReoriteVN::Video splash;

            // Load() starts playback because autoplay is true.
            if (!splash.Load(VideoPath, true)) {
                std::cerr << "[Reorite Splash] Could not load splash video: "
                          << splash.GetError() << std::endl;
                return false;
            }

            // IsPlaying() also makes this loop exit if decoding fails.
            // IsFinished() distinguishes normal EOF from an early stop.
            while (Reorite::Running() && splash.IsPlaying()) {
                Reorite::Update();

                splash.Update();
                splash.Render(
                    0,
                    0,
                    Reorite::Window::width,
                    Reorite::Window::height
                );

                Reorite::Render();
            }

            const bool completed = splash.IsFinished();
            splash.Unload();
            return completed;
        }
    }
}
