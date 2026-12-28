#include "Reorite.h"

int main(){

    Reorite::Window::name = "Audio Example";

    if(!Reorite::Start::Init()){
        return 1;
    }

    Reorite::Audio::Music BGM;

    if(!BGM.Load("assets/background.mp3")){
        Reorite::cleanup();
        return 1;
    }

    BGM.Play();

    while(Reorite::Running()){

        Reorite::Update();

        // Music controls can be called when required.
        // Reorite::Audio::Music::Pause();
        // Reorite::Audio::Music::Resume();

        Reorite::Render();
    }

    Reorite::Audio::Music::Stop();

    BGM.Unload();

    Reorite::cleanup();

    return 0;
}
