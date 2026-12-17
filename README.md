# CS213 – Assignment 3 (Part 2): Board Games Project

**Faculty of Computing and Artificial Intelligence, Cairo University**
**Course:** CS213 Object-Oriented Programming  |  **Supervisor:** Dr. Mohamed El-Ramly
**Group:** A  |  **Section:** S11, S12  |  **Lab:** 7  |  **TA:** Menna Allah Mamdouh

## Team

| Name | ID | Email |
|---|---|---|
| Gehad Khaled Mahmoud | 20250163 | 20250163@stud.fci-cu.edu.eg |
| Shahd Mohamed Abdelmaboud | 20250326 | 20250326@stud.fci-cu.edu.eg |
| Sara Yasser Ibrahim El-Sharkawy | 20250840 | 20250840@stud.fci-cu.edu.eg |
| Sara Mostafa Ali Mostafa | 20251186 | 20251186@stud.fci-cu.edu.eg |

## About

One integrated board-games application built on the provided OOP framework
(`BoardGame_Framework.h`, namespace `bgf`). Every game extends the framework by
inheritance (`Board<T>`, `Player<T>`, `ConsoleUI<T>`). The framework and
`GameEngine` are **not modified** (Open/Closed Principle).

The app has two front ends that share the same game logic:
- **Console** (CLI) with a text menu.
- **GUI** (bonus) built with Qt Quick / QML, connected to the game classes through `GameBridge`.

## Games

| # | Game | Files | Owner |
|---|---|---|---|
| 1 | SUS | `SUS.h/.cpp` | Gehad Khaled |
| 2 | Four-in-a-Row | `Four_in_a_row.h/.cpp` | Gehad Khaled |
| 3 | 5x5 Tic-Tac-Toe | `XO_5x5_Tic_Tac_Toe.h/.cpp` | Shahd Mohamed |
| 4 | Word Tic-Tac-Toe | `Word_Tic_Tac_Toe.h/.cpp` (+ `dic.txt`) | Shahd Mohamed |
| 5 | Misère Tic-Tac-Toe | `Misere_Game.h/.cpp` | Sara Yasser |
| 6 | Diamond Tic-Tac-Toe | `Diamond_TicTacToe.h/.cpp` | Sara Yasser |
| 7 | 4x4 Tic-Tac-Toe | `4-4_TicTacToe.h/.cpp` | Sara Mostafa |
| 8 | Pyramid Tic-Tac-Toe | `pyramid_TicTacToe.h/.cpp` | Sara Mostafa |
| 9 | Numerical Tic-Tac-Toe (group) | `Numerical.h/.cpp` | All |
| 11 | Infinity Tic-Tac-Toe (group) | `Infinity_Tic_Tac_Toe.h/.cpp` | All |
| 13 | Memory Tic-Tac-Toe (group) | `Memory.h/.cpp` | All |
| – | Classic X-O (given example) | `XO_Game.h/.cpp` | Provided |

Player types: **Human**, **Random Computer**, **Smart AI**.
Smart AI (Minimax / Alpha-Beta / rule-based) is available in the individual games.
Numerical, Memory and Infinity support Human and Random only.

## Project structure

```
BoardGame_Framework.h        Given framework (unchanged)
XO_Game.*                    Given XO example
<Game>.h / <Game>.cpp        One pair per game (Board + Smart player + ConsoleUI)
main.cpp                     Console program with menu
XO-Windows.cpp               Given Windows GUI example (not used in the Qt build)
dic.txt                      Word list for Word Tic-Tac-Toe
ui/GameBridge.*              Connects QML screens to the game classes (no game rules)
ui/main_qml.cpp              GUI entry point
qml/                         QML screens and components
resources/                   Images, sprites, QML resource file
CMakeLists.txt               GUI build (Qt 6)
build.ps1 / build-gui.ps1    PowerShell build scripts (console / GUI)
LOGIC_VS_UI.md               Where the logic is and where the UI is
```

## Build and run

Requirements: C++17 compiler. The GUI also needs Qt 6.5+ (tested with Qt 6.12.0, MinGW 64-bit).

**Console**
```powershell
./build.ps1        # builds main.exe from all .cpp files (edit the compiler path inside if needed)
./main.exe
```
Keep `dic.txt` in the same folder as the program (Word Tic-Tac-Toe reads it).

**GUI (Qt Creator)**
1. Open `CMakeLists.txt` in Qt Creator.
2. Choose the kit *Qt 6.x MinGW 64-bit*, build type *Release*, then *Configure Project*.
3. Press `Ctrl+R`. The first configure needs internet once to download the pixel font.

Or run `./build-gui.ps1` (check the Qt/MinGW paths at its top).

## How to play

Choose a game, enter player names, and pick Human / Random / Smart for each side.
Console input is `row column` (Four-in-a-Row: column only; Numerical: `row column number`;
Word: `row column letter`; 4x4: FROM and TO cells). In the GUI, click cells; use the
number/letter tray where the game needs it.

## Links

- GitHub (private repo): https://github.com/gehadkhaled1107-hue/CS213-Games
- Video demo: _add the public video link here_

## Notes

- No `.exe` or object files are included.
- All team members can explain every part of the code.
