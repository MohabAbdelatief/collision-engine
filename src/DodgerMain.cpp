#include <iostream>
#include <raylib.h>
#include "Config.hpp"
int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);


        EndDrawing();
    }
    CloseWindow();
    return 0;
}