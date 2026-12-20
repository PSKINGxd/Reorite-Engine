#include "Reorite.h"

int main() {
    Reorite::Window::name = "Reorite Font Test";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;

    if (!Reorite::Start::Init(false, true)) {
        return 1;
    }

    ReoriteText::Font text;
    text.color = {255, 255, 255, 255};

    if (!text.Load("docs/Roboto-Regular.ttf", 24,
                   "Hello from Reorite Font Renderer!")) {
        Reorite::cleanup();
        return 1;
    }

    while (Reorite::Running()) {
        Reorite::Update();

        text.Draw(60, 20);

        Reorite::Render();
    }

    text.Cleanup();
    Reorite::cleanup();

    return 0;
}
