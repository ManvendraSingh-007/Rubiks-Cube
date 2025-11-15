#include "cubeCLI.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <memory>

using namespace cube;

constexpr std::string_view HELP_TEXT = R"(
********************************************************************************
*                       CUBE CLI - Command Reference                           *
********************************************************************************

[Display Commands]
  dca          - Display cube in 3D array style
  dcf          - Display all 6 individual faces
  df {0-5}     - Display specific face (0=U, 1=R, 2=F, 3=D, 4=L, 5=B)
  dcm          - Display unfolded cross-map view

[Cube State Commands]
  sc, reset    - Reset cube to solved state
  rc           - Randomize cube to scrambled state
  toggle, mode - Toggle display mode (Numbers ↔ Alphabet)

[History & Utility]
  h, his, history    - Show all performed moves
  clshis, erase      - Clear move history
  cls, clear         - Clear terminal screen
  help, ?            - Show this help text

[Rotation Commands]
  Faces: u r f d l b (Up, Right, Front, Down, Left, Back)
  
  Single Turn:  u r f d l b          (90 clockwise)
  Reverse Turn: u' r' f' d' l' b'   (90 counter-clockwise)
  Double Turn:  u2 r2 f2 d2 l2 b2   (180)
  
  Example: "R U R' U' R U2 R'" applies multiple moves

[Navigation]
  exit, quit, q - Exit the program

********************************************************************************
)";

void cube::cubeCLI::welcome()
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

                        ********************************************************************************        
                        *               Welcome to Terminal based 3x3 Cube simulator !                 *
                        *                   Type help to get to know the commands)                     *
                        ********************************************************************************

)";
}

// Cross-platform terminal clear
void cube::cubeCLI::clearTerminal()
{
#if defined(_WIN32) || defined(_WIN64)
    std::system("cls");
#else
    std::system("clear");
#endif
}

namespace
{

    /// Convert string to lowercase (non-mutating)
    /// @param s Input string view
    /// @return Lowercased std::string copy
    [[nodiscard]] inline std::string toLowerCopy(std::string_view s)
    {
        std::string result(s);
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char c)
                       { return std::tolower(c); });
        return result;
    }

    /// Trim whitespace from both ends of string
    /// @param s Input string view
    /// @return Trimmed std::string copy (empty if all whitespace)
    [[nodiscard]] inline std::string trimCopy(std::string_view s)
    {
        constexpr std::string_view WHITESPACE = " \t\r\n";

        const size_t left = s.find_first_not_of(WHITESPACE);
        if (left == std::string_view::npos)
        {
            return {}; // All whitespace
        }

        const size_t right = s.find_last_not_of(WHITESPACE);
        return std::string(s.substr(left, right - left + 1));
    }

    /// Check if character is a valid Rubik's cube face
    /// @param c Character to check
    /// @return true if valid face (u,r,f,d,l,b), false otherwise
    [[nodiscard]] constexpr bool isFaceChar(char c) noexcept
    {
        return (c == 'u' || c == 'r' || c == 'f' ||
                c == 'd' || c == 'l' || c == 'b');
    }

    /// Convert face character to face index
    /// @param c Face character
    /// @return Face index [0-5], or -1 if invalid
    [[nodiscard]] constexpr int faceCharToIndex(char c) noexcept
    {
        switch (c)
        {
        case 'u':
            return 0;
        case 'r':
            return 1;
        case 'f':
            return 2;
        case 'd':
            return 3;
        case 'l':
            return 4;
        case 'b':
            return 5;
        default:
            return -1;
        }
    }

    /// Parse rotation modifier suffix
    /// @param suffix Modifier characters (e.g., "", "'", "2")
    /// @return turnIndex [0=CW, 1=CCW, 2=180°], or -1 if invalid
    [[nodiscard]] constexpr int parseModifier(std::string_view suffix) noexcept
    {
        if (suffix.empty())
        {
            return 0; // Default: clockwise
        }
        else if (suffix == "'")
        {
            return 1; // Counter-clockwise
        }
        else if (suffix == "2")
        {
            return 2; // 180 degrees
        }
        return -1; // Invalid modifier
    }

}

/// Parse and apply a single rotation move
/// @param token The move string to parse
/// @param cubeInstance Reference to cube to apply move to
/// @return true if move was valid and applied successfully
[[nodiscard]] bool handleRotationCommand(
    std::string_view token,
    cube::Cube &cubeInstance)
{
    // Validate token not empty
    if (token.empty())
    {
        return false;
    }

    // Convert to lowercase for case-insensitive input
    const std::string lowerToken = toLowerCopy(token);

    // Validate face character
    if (!isFaceChar(lowerToken[0]))
    {
        std::cerr << "  -> Invalid face: '" << lowerToken[0]
                  << "'. Use: u, r, f, d, l, b\n";
        return false;
    }

    const int faceIndex = faceCharToIndex(lowerToken[0]);
    if (faceIndex < 0)
    {
        return false;
    }

    // Parse modifier (CW, CCW, 180)
    const std::string_view modifier =
        (lowerToken.size() > 1) ? std::string_view(lowerToken).substr(1) : "";

    const int turnIndex = parseModifier(modifier);
    if (turnIndex < 0)
    {
        std::cerr << "  -> Invalid move format: '" << token
                  << "'. Use: u, u', u2\n";
        return false;
    }

    // Validate token length (face char + optional modifier)
    if (lowerToken.size() > 2)
    {
        std::cerr << "  -> Move too long: '" << token
                  << "' (expected: face + optional ' or 2)\n";
        return false;
    }

    // Apply the move to the cube
    if (!cubeInstance.applyMove(faceIndex, turnIndex))
    {
        std::cerr << "  -> Cube logic rejected move: '" << token << "'\n";
        return false;
    }

    std::cout << "  -> " << token << '\n';
    return true;
}

void cube::cubeCLI::processCommand(std::string_view input)
{
    const std::string trimmed = trimCopy(input);
    if (trimmed.empty())
    {
        return;
    }

    const std::string lower = toLowerCopy(trimmed);
    static std::vector<std::string> movesHistory;
    bool shouldDisplay = true; // Flag to control automatic cube display

    // DISPLAY COMMANDS
    if (lower == "dca")
    {
        cubeInstance.displayCube3d();
        shouldDisplay = false;
    }
    else if (lower == "dcf")
    {
        cubeInstance.displayCube();
        shouldDisplay = false;
    }
    else if (lower == "dcm")
    {
        cubeInstance.displayCrossMap();
        shouldDisplay = false;

        // CUBE STATE COMMANDS
    }
    else if (lower == "reset" || lower == "sc")
    {
        cubeInstance.reset();
        std::cout << "-> Cube reset to SOLVED state\n";
    }
    else if (lower == "rc")
    {
        cubeInstance.randomize();
        std::cout << "-> Cube randomized to SCRAMBLED state\n";

        // MODE TOGGLE
    }
    else if (lower == "toggle" || lower == "mode")
    {
        cubeInstance.colorMode = !cubeInstance.colorMode;
        const std::string mode = cubeInstance.colorMode ? "Alphabet" : "Numbers";
        std::cout << "-> Display mode: " << mode << '\n';
        shouldDisplay = false;

        // SCREEN CLEAR
    }
    else if (lower == "cls" || lower == "clear" || lower == "wipe")
    {
        clearTerminal();
        shouldDisplay = false;

        // HELP TEXT
    }
    else if (lower == "?" || lower == "help" || lower == "h")
    {
        std::cout << HELP_TEXT;
        shouldDisplay = false;

        // MOVE HISTORY
    }
    else if (lower == "h" || lower == "his" || lower == "history")
    {
        if (movesHistory.empty())
        {
            std::cout << "\n[ No moves performed yet ]\n\n";
        }
        else
        {
            std::cout << "\n[ Move History ]\n";
            for (size_t i = 0; i < movesHistory.size(); ++i)
            {
                std::cout << movesHistory[i];
                if ((i + 1) % 8 == 0)
                {
                    std::cout << '\n';
                }
                else
                {
                    std::cout << " > ";
                }
            }
            std::cout << "\n\n";
        }
        shouldDisplay = false;
    }
    else if (lower == "clshis" || lower == "erase")
    {
        movesHistory.clear();
        std::cout << "-> Move history cleared\n";
        shouldDisplay = false;

        // ROTATION MOVES - Split by whitespace and apply each token
    }
    else if (!lower.empty() && isFaceChar(lower[0]))
    {
        std::stringstream ss(trimmed);
        std::string token;
        int successCount = 0;

        while (ss >> token)
        {
            if (handleRotationCommand(token, cubeInstance))
            {
                movesHistory.push_back(token);
                ++successCount;
            }
        }

        if (successCount == 0)
        {
            std::cerr << "  -> No valid moves in sequence\n";
            shouldDisplay = false;
        }

        // UNKNOWN COMMAND
    }
    else
    {
        std::cerr << "-> Unknown command: '" << input
                  << "'\n  Type 'help' for available commands\n";
        shouldDisplay = false;
    }

    // Auto-display cube state after state-changing commands
    if (shouldDisplay)
    {
        cubeInstance.displayCube();
    }
}

void cube::cubeCLI::startInteractiveMode()
{
    welcome();

    while (loopStatus)
    {
        std::string line;
        std::cout << "\n>>> ";

        // Read user input
        if (!std::getline(std::cin, line))
        {
            std::cout << "\n";
            break;
        }

        // Trim and check if empty
        const std::string trimmed = trimCopy(line);
        if (trimmed.empty())
        {
            continue;
        }

        // Check for exit commands
        const std::string lower = toLowerCopy(trimmed);
        if (lower == "exit" || lower == "quit" || lower == "q")
        {
            loopStatus = false;
            break;
        }

        processCommand(trimmed);
    }

    std::cout << "\n-> Thank you for using Cube CLI. Goodbye!\n";
}