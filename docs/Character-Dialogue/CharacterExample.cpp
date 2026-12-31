#include "Reorite.h"

int main() {
    Reorite::Start::Init();

    ReoriteVN::Character character;

    character.CharacterNameColor = {255, 200, 100, 255};

    if (!character.Define("Alex","assets/fonts/Arial.ttf",12)) {
        return -1;
    }

    while (Reorite::Running()) {
        Reorite::Update();

        character.Say("Welcome to Reorite Engine!");

        Reorite::Render();
    }

    character.Unload();

    Reorite::cleanup();
    return 0;
}
