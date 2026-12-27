#include <raylib.h>
#include "Config.hpp"
#include "Controls.hpp"
#include <vector>
#include "DodgerGame.hpp"
#include "DodgerRender.hpp"

// ATTRIBUTES
constexpr int FPS = 60;

int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    Game game;
    std::vector<Particle> particles{createParticles()};

    // PARTICLE SPEED
    float particleSpeedMultiplier = 1.0f;

    while (!WindowShouldClose()) {
        // GAME START
        if (game.currentGameState == GameState::Starting && IsKeyPressed(KEY_ENTER)) {
            game.currentGameState = GameState::Playing;
        }
        // GAME RESET
        if (game.currentGameState == GameState::GameOver && IsKeyPressed(KEY_R)) {
            game = Game{};
            game.currentGameState = GameState::Playing;
        }

        // GAME IS ACTIVE
        if (game.currentGameState == GameState::Playing) {
            game.spawnTimer += GetFrameTime();
            game.survivalTimer += GetFrameTime();
            game.score = static_cast<int>(game.survivalTimer * 10);

            // DIFFICULTY PICKER
            game.currentLevel = getDifficulty(game.survivalTimer);

            particleSpeedMultiplier = static_cast<float>(game.currentLevel.fallingSpeed) / easy.fallingSpeed;

            // ENEMY SPAWNER
            spawnEnemies(game);

            // CONTROLS
            moveCircle(game.player, speed);
            keepPlayerBelowHUD(game.player);

            // ENEMY FALL
            updateEnemies(game.enemies);
        }

        // CHECK COLLISION BETWEEN PLAYER & ENEMY
        bool isPlayerHit = checkPlayerHit(game.player, game.enemies);
        if (isPlayerHit) {
            game.currentGameState = GameState::GameOver;
        }

        // MOVE PARTICLES IN THE BACKGROUND
        moveParticles(particles, particleSpeedMultiplier);

        BeginDrawing();

        drawBackground(particles);

        if (game.currentGameState != GameState::Starting) {
            drawPlayer(game.player, isPlayerHit);
            drawEnemies(game.enemies);
            drawHUD(game.currentLevel, game.score, game.survivalTimer);
            // GAME OVER
            if (game.currentGameState == GameState::GameOver) {
                drawGameOver(game.score, game.survivalTimer);
            }
        } else {
            drawStartScreen();
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
