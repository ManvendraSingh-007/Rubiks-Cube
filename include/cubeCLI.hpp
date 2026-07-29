#pragma once

#include "cube.hpp"

namespace cube
{
    class cubeCLI
    {
    private:
        Cube cubeInstance;     // The actual cube object this CLI manages
        bool loopStatus = true;

        void welcome();
        void clearTerminal();
        void processCommand(std::string_view command);

    public:
        cubeCLI() = default; // Constructor
        void startInteractiveMode();
    };
}