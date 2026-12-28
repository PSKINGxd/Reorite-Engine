#include "Reorite.h"

int main(){

    Reorite::Window::name = "SFX Example";

    if(!Reorite::Start::Init()){
        return 1;
    }

    Reorite::Audio::SFX Click;

    Click.Load("assets/click.wav");

    while(Reorite::Running()){

        Reorite::Update();

        // Play sound when required.
        // Click.Play(0);

        Reorite::Render();
    }

    Click.Unload();

    Reorite::cleanup();

    return 0;
}
