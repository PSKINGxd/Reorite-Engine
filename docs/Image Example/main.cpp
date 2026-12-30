#include "Reorite.h"

int main(){

    // Window Configuration
    Reorite::Window::name = "Reorite Image Test";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    // System Configuration
    Reorite::System::renderer = Reorite::System::RendererType::Accelerated;
    Reorite::System::Vsync = true;

    // Initialize Engine
    if(!Reorite::Start::Init()){
        return 1;
    }

    // Load Image
    Reorite::Image::Texture background;

    background.Load("Asset/background.png");

    // Application Loop
    while(Reorite::Running()){

        Reorite::Update();

        // Draw using configured window dimensions
        background.Draw(0, 0);

        // Draw using custom dimensions
        // background.Draw(100, 100, 256, 256);

        Reorite::Render();
    }

    // Release Image Texture
    background.Unload();

    // Cleanup Engine
    Reorite::cleanup();

    return 0;
}
