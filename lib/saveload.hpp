#pragma once

#include <fstream>
#include <filesystem>

#include "src/helper.hpp"
#include "lib/json.hpp"

using json = nlohmann::ordered_json;

namespace ReoriteSaveLoad{
    static bool CreateDir(std::filesystem::path path = "Reorite"){
        std::error_code mkdir;
        std::string er;
        std::filesystem::create_directories(path, mkdir);
        if(mkdir){
            er = mkdir.message();
            Reorite::msgBoxA(er.c_str(), EngWARNING);
            return false;
        }
        return true;
    }
    static void Save(){
        json save;
        std::filesystem::path savepath = "Reorite";
        CreateDir(savepath);

        std::ofstream savefile(savepath / "Renderer Configuration.json");
        if(!savefile){
            Reorite::msgBoxA("Cannot Create a Save File");
            return;
        }

        save["Screen"]["Title"] = Reorite::Window::name;
        save["Screen"]["Width"] = Reorite::Window::width;
        save["Screen"]["Height"]= Reorite::Window::height;
        save["Screen"]["Vsync"] = Reorite::System::Vsync;
        save["Screen"]["GPU"]   = (Reorite::System::renderer == Reorite::System::RendererType::Accelerated) ? "Accelerated" : "Software";

        savefile << save.dump(4);
        savefile.close();
    }

    static void Load(){
        json load;
        std::filesystem::path loadpath = "Reorite/Renderer Configuration.json";
        bool rendererB = (Reorite::System::renderer == Reorite::System::RendererType::Accelerated) ? true : false;

        std::ifstream loadfile(loadpath);

        if(!loadfile.is_open()){
            std::cout << "No Save File Found Creating One" << std::endl;
            ReoriteSaveLoad::Save();
            return;
        }

        loadfile >> load;
        loadfile.close();
        Reorite::Window::name    = load.at("Screen").at("Title").get<std::string>();
        Reorite::Window::width   = load.at("Screen").at("Width").get<int>();
        Reorite::Window::height  = load.at("Screen").at("Height").get<int>();
        Reorite::System::Vsync   = load.at("Screen").at("Vsync").get<bool>();
        std::string renderer= load.at("Screen").at("GPU").get<std::string>();

        if(renderer == "Accelerated") Reorite::System::renderer = Reorite::System::RendererType::Accelerated;
        else if(renderer == "Software") Reorite::System::renderer = Reorite::System::RendererType::Software;
        else Reorite::System::renderer = Reorite::System::RendererType::Software;
    }
}