#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"

constexpr int PLAYER_RADIUS = 25;
constexpr int FPS = 60;

int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    Circle player{screenWidth / 2, screenHeight / 2, PLAYER_RADIUS};

    while (!WindowShouldClose()) {
        moveCircle(player, speed);

        BeginDrawing();

        ClearBackground(WHITE);
        DrawCircle(player.x, player.y, static_cast<float>(player.radius), RED);



        EndDrawing();
    }
    CloseWindow();
    return 0;
}