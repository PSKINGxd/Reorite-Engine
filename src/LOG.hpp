#pragma once

#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>

class ReoriteLog{
public:
    template<typename T>
    static void start(T msg = "START", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[START] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void start(std::ofstream &logfile, T msg = "START", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[START] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[START] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void error(T msg = "ERROR", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[ERROR] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void error(std::ofstream &logfile, T msg = "ERROR", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[ERROR] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[ERROR] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void warning(T msg = "WARNING", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[WARNING] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void warning(std::ofstream &logfile, T msg = "WARNING", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[WARNING] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[WARNING] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void info(T msg = "INFO", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[INFO] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void info(std::ofstream &logfile, T msg = "INFO", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[INFO] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[INFO] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void ok(T msg = "OK", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[OK] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void ok(std::ofstream &logfile, T msg = "OK", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[OK] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[OK] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void test(T msg = "TEST", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[TEST] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void test(std::ofstream &logfile, T msg = "TEST", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[TEST] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[TEST] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
};