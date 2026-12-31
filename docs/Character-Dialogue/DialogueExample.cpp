#include "Reorite.h"

int main() {
    Reorite::Start::Init();

    ReoriteText::Dialogue dialogue;

    dialogue.Color = {255, 255, 255, 255};

    if (!dialogue.Load("assets/fonts/Arial.ttf", 20)) {
        return -1;
    }

    dialogue.SetText("Welcome to Reorite Engine!");

    while (Reorite::Running()) {
        Reorite::Update();

        dialogue.Draw(50, 50);

        Reorite::Render();
    }

    dialogue.Unload();

    Reorite::cleanup();
    return 0;
}
