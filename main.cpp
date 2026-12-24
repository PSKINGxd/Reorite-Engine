#include "Reorite.h"
#include "VN/Video.hpp"

int main(){
    std::cout << "Main Started" << std::endl;
    Reorite::Window::name = "Reorite Engine";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;
    Reorite::System::renderer = Reorite::System::RendererType::Accelerated;
    Reorite::System::Vsync = true;
    if(!Reorite::Start::Init(false, true)){
        std::cerr << "Init Failed" << std::endl;
        return -1;
    }

    ReoriteVN::Video video;
    if(!video.Load("docs/Videos/PS.mp4", true)){
        ReoriteLog::error("Video Cannot Load");
        Reorite::errorCleanup("Video Cannot Load");
        return -1;
    }

    Reorite::About::Engine();
    Reorite::About::License();
    Reorite::About::LibrariesUsed();

    Reorite::Image::Texture image;
    image.Load("docs/reorite-engine-logo.png"); // Maintain only PNG Will Work

    ReoriteText::Font text;
    text.color = {255, 255, 255};
    text.Load("docs/Roboto-Regular.ttf", 24, "HELLO from REORITE FONT RENDERER");

    ReoriteVN::Character A;
    A.FontFilePath = "docs/Roboto-Regular.ttf";
    A.Define("PS");

    Reorite::MainRectColor::colorR = 255;   //}
    Reorite::MainRectColor::colorG = 100;   //} Rectangle Main Color
    Reorite::MainRectColor::colorB = 50;    //}

    int x, y;

    while(Reorite::Running()){
        Reorite::Update();

        Reorite::Mouse::FuncExampleKeys();
        Reorite::Mouse::GetMousePosition(x, y);
        Reorite::Keyboard::FuncExampleKeys();

        Reorite::Draw::Point(50, 50);
        Reorite::Draw::Line(100, 100, 300, 200);

        Reorite::Draw::HorizontalLine(100, 250, 200);
        Reorite::Draw::VerticalLine(350, 100, 150);

        Reorite::Draw::Rectangle(10, 100, 40, 60);
        Reorite::Draw::RectangleBound(100, 200, 50, 50);

        Reorite::Draw::Circle(450, 200, 50);
        Reorite::Draw::FilledCircle(600, 200, 50);

        // image.Draw(100, 100); // x, y location
        //image.Draw(500, 100, 800, 800); // x, y, w, h dimentions

        //Font Renderer
        text.Draw(60, 2);

        //Character System
        A.Say("Hi");

        video.Render(0, 0, 800, 600);
        video.Play();

        Reorite::Render();
    }

    video.Unload();

    A.Unload(); // Unload Character(Even tough it Have Destructor But it's a Good Habit ;) )
    text.Cleanup(); // Aleays Cleanup after Drawing to Release Used Resources
    image.Unload(); // Always Unload after Drawing & Quitting the Renderer
    Reorite::cleanup();

    return 0;
}