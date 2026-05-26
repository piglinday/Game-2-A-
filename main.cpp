#include <iostream>
#include <windows.h> // Required for Sleep()
#include <conio.h>   // Required for _kbhit() and _getch()

const int LANE_WIDTH = 15;
const int LANE_HEIGHT = 20;

int main() {
    int playerPos = LANE_WIDTH / 2; // Start in the middle lane
    bool isPlaying = true;
    char input;

    // THE REAL-TIME GAME LOOP
    while (isPlaying) {
        // 1. RENDER PHASE (Redrawing the lane grid every frame)
        std::system("cls");

        std::cout << "SCORE: [Calculating...]\n";
        std::cout << "|";
        for (int i = 0; i < LANE_WIDTH; ++i) {
            if (i == playerPos) {
                std::cout << "A"; // Character avatar representing Ameswar
            }
            else {
                std::cout << " ";
            }
        }
        std::cout << "|\n";
        std::cout << "Press 'A' to move Left, 'D' to move Right, 'Q' to Quit.\n";
        // 2. INPUT PHASE (Asynchronous / Non-Blocking)
        if (_kbhit()) {
            input = _getch(); // Grab the key instantly

            switch (input) {
            case 'a':
            case 'A':
                if (playerPos > 0) playerPos--; // Prevent moving past left boundary
                break;
            case 'd':
            case 'D':
                if (playerPos < LANE_WIDTH - 1) playerPos++; // Prevent moving past right boundary
                break;
            case 'q':
            case 'Q':
                isPlaying = false;
                break;
            }
        }

        // 3. UPDATE PHASE (Time updates happen automatically here)
        // [Your mechanics go here!]

        // 4. FRAME TIMING CONTROL
        Sleep(50); // Pause for 50 milliseconds (~20 Frames Per Second)
    }

    std::system("cls");
    std::cout << "Game Loop Terminated cleanly.\n";
    return 0;
}