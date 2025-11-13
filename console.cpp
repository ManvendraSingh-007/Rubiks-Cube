#include <iostream>
#include <limits>
#include <cstdlib>
#include "cube.hpp"

std::string helpQuery = R"(dca - Display Cube in Array Style
dcf - Display all Individual Faces
df - Display Particular face {0, 1, 2, 3, 4, 5}
cm - Display unfolded view of Cube (Cross Map)
sc - reset cube to an solved state
rc - randomize cube to an scrammbled state
cls - Clear the terminal
toggle - Change the display mode to Numbers or Alphabet

-- Rotation Commands

U - Clockwise Rotation on U {White, 0} 
R - Clockwise Rotation on R {Red, 1} 
F - Clockwise Rotation on F {Green, 2}
D - Clockwise Rotation on D {Yellow, 3}
L - Clockwise Rotation on L {Orange, 4}
B - Clockwise Rotation on B {Blue, 5}

U2 - 180-degree turn on U face
R2 - 180-degree turn on R face
F2 - 180-degree turn on F face
D2 - 180-degree turn on D face
L2 - 180-degree turn on L face
B2 - 180-degree turn on B face

U' - Counter-clockwise rotation on U face
R' - Counter-clockwise rotation on R face
F' - Counter-clockwise rotation on F face
D' - Counter-clockwise rotation on D face
L' - Counter-clockwise rotation on L face
B' - Counter-clockwise rotation on B face)";

void welcome()
{
    std::cout << R"(      .-------.-------.-------.                                                                .-------.-------.-------.
     /       /       /       /|                                                 *              |\       \       \       \
    '-------'-------'-------' |        R__                  I                                  | '-------'-------'-------'
   /       /       /       /| |           \     .   __B____/ \   .                             | |\       \       \       \
  '-------'-------'-------' | .            \       /          \                       *        . | '-------'-------'-------'
 /       /       /       /| |/|             \__U_/             \___            S               |\| |\       \       \       \
.-------.-------.-------. | / |       *                            |      ____/                | \ | .-------.-------.-------.	
|       |       |       | |/| .                                    K'____/                     . |\| |	     |       |       |
|       |       |       | / |/|               .          *                                     |\| \ |       |       |       |
|-------|-------|-------./| / |          C_                                     *              | \ |\.-------|-------|-------|	
|       |       |       | |/| .            \                ____B____                          . |\| |       |       |       |
|       |       |       | / |/     .        \           ___/          \___E             *       \| \ |       |       |       |	
|-------|-------|-------./| /                |         /                                         \ |\.-------|-------|-------|	
|       |       |       | |.                  \__U____/         *         .                       .| |       |       |       |	
|       |       |       | /     *                                                       .          \ |       |       |       |	
.-------.-------.-------./                                  .                                        \.-------.-------.-------.

                                        Welcome to Terminal based 3x3 Cube simulator !
                                            Type help to get to know the commands)
                                        . ... ... ... ... ... ... ... ... ... ... ... .
)";
}

void clearTerminal() {
    // Check if the OS is Windows (defined by _WIN32 or _WIN64)
    #if defined(_WIN32) || defined(_WIN64)
        std::system("cls");
    #else
        // non-Windows (Linux, macOS, etc.) use "clear"
        std::system("clear");
    #endif
}

void processCommand(std::string &command, cube::Cube &cube)
{
    std::transform(command.begin(), command.end(), command.begin(), ::tolower);

    if (command == "help" || command == "h")
    {
        std::cout << "#========================================================#\n";
        std::cout << helpQuery;
        std::cout << "\n#========================================================#\n";
    }
    else if (command == "dca" || command == "display")
    {
        cube.displayCube3d();
    }
    else if (command == "dcf")
    {
        cube.displayCube();
    }
    else if (command == "df")
    {
        std::cout << "Face (0-5) : ";
        int face{};
        std::cin >> face;
        cube.displayFace(face); // Example, display face 0
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    else if (command == "cm")
    {
        cube.displayCrossMap();
    }
    else if (command == "sc" || command == "reset")
    {
        cube.reset();
        std::cout << "Cube reset to a solved state.\n";
    }
    // Handle rotation commands (U, U', U2, R, etc.)
    else if (command.length() >= 1 && (command[0] == 'u' || command[0] == 'r' || command[0] == 'f' ||
                                       command[0] == 'd' || command[0] == 'l' || command[0] == 'b'))
    {
        int faceIndex = -1;
        int turnIndex = 0; // Default to CW

        // Map char to faceIndex
        if (command[0] == 'u')
            faceIndex = 0;
        else if (command[0] == 'r')
            faceIndex = 1;
        else if (command[0] == 'f')
            faceIndex = 2;
        else if (command[0] == 'd')
            faceIndex = 3;
        else if (command[0] == 'l')
            faceIndex = 4;
        else if (command[0] == 'b')
            faceIndex = 5;

        // Check for modifiers (' or 2)
        if (command.length() == 2)
        {
            if (command[1] == '\'')
                turnIndex = 1;
            else if (command[1] == '2')
                turnIndex = 2;
        }

        if (!cube.applyMove(faceIndex, turnIndex))
        {
            std::cout << "Failed to apply move: Invalid parameters generated internally.\n";
        }

        cube.displayCube();
    }

    else if (command == "toggle" || command == "mode")
    {
        if (cube.colorMode) cube.colorMode = false;
        else cube.colorMode = true;
    }

    else if (command == "cls")
        clearTerminal();

    else
    {
        std::cout << "Unknown command: '" << command << "'. Type 'help' for options.\n";
    }
}

int main()
{

    cube::Cube c1;

    bool loopStatus{true};
    welcome();
    while (loopStatus)
    {
        std::string command;
        std::cout << "Enter a command >>> ";
        std::getline(std::cin, command); // Reads the whole line, including spaces.

        if (command == "exit" || command == "quit" || command == "q")
        {
            loopStatus = false;
        }
        else
        {
            processCommand(command, c1);
        }
    }

    std::cout << "\nExiting...";

    return 0;
}