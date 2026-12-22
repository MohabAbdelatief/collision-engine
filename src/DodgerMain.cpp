#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"

constexpr int PLAYER_RADIUS = 25;
constexpr int FPS = 60;
constexpr int ENEMY_RADIUS = 10;
constexpr  int ENEMY_FALL_SPEED = 2;
int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    Circle player{screenWidth / 2, screenHeight / 2, PLAYER_RADIUS};
    Circle enemy{GetRandomValue(ENEMY_RADIUS, screenWidth - ENEMY_RADIUS), -ENEMY_RADIUS, ENEMY_RADIUS};
    while (!WindowShouldClose()) {
        moveCircle(player, speed);
        enemy.y+= ENEMY_FALL_SPEED;
        if (enemy.y - ENEMY_RADIUS > screenHeight) {
            enemy.x = GetRandomValue(ENEMY_RADIUS, screenWidth - ENEMY_RADIUS);
            enemy.y = -ENEMY_RADIUS;
        }

        BeginDrawing();

        ClearBackground(WHITE);
        DrawCircle(player.x, player.y, static_cast<float>(player.radius), BLACK);
        DrawCircle(enemy.x, enemy.y, static_cast<float>(enemy.radius), RED);



        EndDrawing();
    }
    CloseWindow();
    return 0;
}