#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"
#include <vector>

constexpr int PLAYER_RADIUS = 25;
constexpr int FPS = 60;
constexpr int ENEMY_RADIUS = 10;
constexpr int ENEMY_FALL_SPEED = 2;
constexpr float SPAWN_INTERVAL = 1.0f;

struct Enemy {
    Circle body;
    int fallSpeed;

    static Enemy create() {
        return Enemy{
            {GetRandomValue(ENEMY_RADIUS, screenWidth - ENEMY_RADIUS), -ENEMY_RADIUS, ENEMY_RADIUS}, ENEMY_FALL_SPEED
        };
    };

    bool isOffScreen() const {
        return body.y - body.radius > screenHeight;
    }
};


int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    Circle player{screenWidth / 2, screenHeight / 2, PLAYER_RADIUS};
    std::vector<Enemy> enemies;

    float spawnTimer = 0.0f;
    while (!WindowShouldClose()) {
        spawnTimer += GetFrameTime();
        if (spawnTimer >= SPAWN_INTERVAL) {
            Enemy enemy = Enemy::create();
            enemies.push_back(enemy);
            spawnTimer = 0.0f;
        }

        moveCircle(player, speed);

        for (auto &enemy: enemies) {
            enemy.body.y += enemy.fallSpeed;
            std::erase_if(enemies, [](const Enemy &enemy) {
                return enemy.isOffScreen();
            });
        }

        BeginDrawing();

        ClearBackground(WHITE);
        DrawCircle(player.x, player.y, static_cast<float>(player.radius), BLACK);
        DrawText(TextFormat("Enemies: %d", static_cast<int>(enemies.size())), 10, 10, 30, BLACK);
        for (const auto &enemy: enemies) {
            DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius), RED);
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
