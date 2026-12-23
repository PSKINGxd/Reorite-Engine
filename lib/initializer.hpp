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
        //Variables
        std::string Er;
        std::error_code mkDir;
        std::error_code delDir;
        std::filesystem::path temp = "ReoriteStartupInitializer";
        
        std::filesystem::create_directories(temp, mkDir);
        if(mkDir){
            Er = mkDir.message();
            Reorite::msgBoxA(Er.c_str());
            return false;
        }

        std::ofstream tempfile(temp / "ReoriteTEMP.txt");
        if(!tempfile){
            ReoriteLog::error("Cannot Create Any Files");
            Reorite::msgBoxA("Cannot Create any Files");
            return false;
        }
        tempfile << "PS";
        tempfile.close();
        std::filesystem::remove_all(temp, delDir);
        if(delDir){
            Er = delDir.message();
            
            Reorite::msgBoxA(Er.c_str());
            return false;
        }

        return true;
    }
};