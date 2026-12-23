#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"
#include <vector>


#include "Collision.hpp"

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
    Color playerColor = BLUE;
    std::vector<Enemy> enemies;
    float spawnTimer = 0.0f;

    bool isGameOver = false;
    while (!WindowShouldClose()) {
        if (isGameOver && IsKeyPressed(KEY_R)) {
            isGameOver = false;
            enemies.clear();
            player.x = screenWidth / 2;
            player.y = screenHeight / 2;
            spawnTimer = 0;
        }
        if (!isGameOver) {
            spawnTimer += GetFrameTime();
            if (spawnTimer >= SPAWN_INTERVAL) {
                Enemy enemy = Enemy::create();
                enemies.push_back(enemy);
                spawnTimer = 0.0f;
            }

            moveCircle(player, speed);


            for (auto &enemy: enemies) {
                enemy.body.y += enemy.fallSpeed;
            }
            std::erase_if(enemies, [](const Enemy &enemy) {
                return enemy.isOffScreen();
            });
        }

        bool isPlayerHit = false;
        // CHECK COLLISION BETWEEN PLAYER & ENEMY
        for (const auto &enemy: enemies) {
            if (circlesOverlap(enemy.body, player)) {
                isPlayerHit = true;
                isGameOver = true;
            }
        }
        BeginDrawing();

        ClearBackground(WHITE);
        DrawCircle(player.x, player.y, static_cast<float>(player.radius), isPlayerHit ? RED : playerColor);
        DrawText(TextFormat("Enemies: %d", static_cast<int>(enemies.size())), 10, 10, 30, BLACK);
        for (const auto &enemy: enemies) {
            DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius), RED);
        }

        if (isGameOver) {
            int textWidth = MeasureText("Game Over", 60);
            int textX = (screenWidth - textWidth) / 2;
            DrawText("Game Over", textX, 100, 60, GRAY);
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
