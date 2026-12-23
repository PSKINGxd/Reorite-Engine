#pragma once

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

#include "src/helper.hpp"
#include "src/LOG.hpp"

class ReoriteInit{
protected:
    static bool Initializer(){
        //LOG File
        Reorite::System::CreateDirectories("Reorite");
        std::ofstream LOG("Reorite/Initializer.log");
        LOG << std::unitbuf;

        //Variables
        std::string Er;
        std::error_code mkDir;
        std::error_code delDir;
        std::filesystem::path temp = "ReoriteStartupInitializerSetupAllThingAllTimeTemporaryFileNameDontMatterAtAllDontMindIt";
        LOG << "Initializer Variables Configured!\n";
        
        std::filesystem::create_directories(temp, mkDir);
        if(mkDir){
            LOG << mkDir.message();
            LOG.close();

            Er = mkDir.message();
            Reorite::msgBoxA(Er.c_str());
            return false;
        }
        LOG << "Created Directories Part: Successful!\n";

        std::ofstream tempfile(temp / "ReoriteTEMP.txt");
        if(!tempfile){
            LOG << "Initializer Cannot Create Any Files\n";
            LOG.close();

            ReoriteLog::error("Cannot Create Any Files");
            Reorite::msgBoxA("Cannot Create any Files");
            return false;
        }
        tempfile << "PS";
        tempfile.close();
        std::filesystem::remove_all(temp, delDir);
        if(delDir){
            LOG << delDir.message();
            LOG.close();

            Er = delDir.message();
            
            Reorite::msgBoxA(Er.c_str());
            return false;
        }
        LOG << "Delete Temp File Part: Successful\n";
        LOG.close();

        return true;
    }
};