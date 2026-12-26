#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"
#include <vector>
#include "Collision.hpp"

struct Particle {
    float x;
    float y;
    float radius;
    float speed;
};

enum class GameState {
    Starting, Playing, GameOver
};

// HUD
constexpr int HUD_MARGIN{20};
constexpr int HUD_PADDING{20};
const int LABEL_FONT_SIZE{18};
const int TEXT_FONT_SIZE{30};
constexpr Rectangle startButton{screenWidth / 2 - 150, 310, 300, 50};

// GAME OVER PANEL
constexpr int GAMEOVER_PANEL_WIDTH{400};
constexpr int GAMEOVER_PANEL_HEIGHT{300};
constexpr int GAMEOVER_PANEL_X{screenWidth / 2 - GAMEOVER_PANEL_WIDTH / 2};
constexpr int GAMEOVER_PANEL_Y{screenHeight / 2 - GAMEOVER_PANEL_HEIGHT / 2};
constexpr Rectangle GAME_OVER_PANEL{GAMEOVER_PANEL_X, GAMEOVER_PANEL_Y, GAMEOVER_PANEL_WIDTH, GAMEOVER_PANEL_HEIGHT};

// MARK: - COLORS
constexpr Color PLAYER_COLOR{34, 211, 238, 255};
constexpr Color BACKGROUND_COLOR{15, 23, 42, 255};
constexpr Color ENEMY_COLOR{251, 113, 133, 255};
constexpr Color TEXT_COLOR{248, 250, 252, 255};
constexpr Color HUD_PANEL_COLOR{30, 40, 59, 255};
constexpr Color LABEL_COLOR{148, 163, 184, 255};
// DIFFICULTY COLORS
constexpr Color EASY_DIFFICULTY_COLOR{74, 222, 128, 255};
constexpr Color MEDIUM_DIFFICULTY_COLOR{251, 191, 36, 255};
constexpr Color HARD_DIFFICULTY_COLOR{251, 146, 60, 255};
constexpr Color EXTREME_DIFFICULTY_COLOR{244, 63, 94, 255};
// PLAYER GLOW COLORS
const Color PLAYER_OUTER_GLOW = Fade(PLAYER_COLOR, 0.06f);
const Color PLAYER_MIDDLE_GLOW = Fade(PLAYER_COLOR, 0.12f);
const Color PLAYER_INNER_GLOW = Fade(PLAYER_COLOR, 0.24f);
constexpr Color PLAYER_BODY_GLOW{165, 243, 252, 255};
// ENEMY GLOW COLORS
constexpr Color ENEMY_BODY_GLOW{253, 164, 175, 255};
const Color ENEMY_OUTER_GLOW = Fade(ENEMY_COLOR, 0.08f);
const Color ENEMY_INNER_GLOW = Fade(ENEMY_COLOR, 0.18f);


// ATTRIBUTES
constexpr int PLAYER_RADIUS = 25;
constexpr int FPS = 60;
constexpr int ENEMY_RADIUS = 10;
constexpr int ENEMY_FALL_SPEED = 2;
constexpr float SPAWN_INTERVAL = 1.0f;

// DIFFICULTY
constexpr float EASY_SPAWN_INTERVAL = 0.25f;
constexpr float MEDIUM_SPAWN_INTERVAL = 0.20f;
constexpr float HARD_SPAWN_INTERVAL = 0.12f;
constexpr float EXTREME_SPAWN_INTERVAL = 0.08f;
float particleSpeedMultiplier = 1.0f;

// FALLING SPEED
constexpr int EASY_FALLING_SPEED = 5;
constexpr int MEDIUM_FALLING_SPEED = 8;
constexpr int HARD_FALLING_SPEED = 9;
constexpr int EXTREME_FALLING_SPEED = 12;

struct Enemy {
    Circle body;
    int fallSpeed;

    static Enemy create(int fallingSpeed) {
        return Enemy{
            {GetRandomValue(ENEMY_RADIUS, screenWidth - ENEMY_RADIUS), -ENEMY_RADIUS, ENEMY_RADIUS}, fallingSpeed
        };
    };

    bool isOffScreen() const {
        return body.y - body.radius > screenHeight;
    }
};


int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    constexpr Rectangle GAME_STATS{HUD_MARGIN, HUD_MARGIN, screenWidth - (HUD_MARGIN * 2), 100};
    const int TIME_TEXT_WIDTH{MeasureText("TIME", LABEL_FONT_SIZE)};
    const int TIME_TEXT_X{(screenWidth / 2) - (TIME_TEXT_WIDTH / 2)};

    const int SCORE_LABEL_WIDTH{MeasureText("SCORE", LABEL_FONT_SIZE)};
    const int SCORE_LABEL_X{screenWidth - HUD_MARGIN - HUD_PADDING - SCORE_LABEL_WIDTH};


    Circle player{screenWidth / 2, screenHeight / 2, PLAYER_RADIUS};
    std::vector<Enemy> enemies;
    std::vector<Particle> particles;

    for (size_t i = 0; i < 40; i++) {
        Particle particle;
        particle.x = GetRandomValue(0, screenWidth);
        particle.y = GetRandomValue(0, screenHeight);
        particle.radius = GetRandomValue(1, 3);
        particle.speed = GetRandomValue(10, 30);
        particles.push_back(particle);
    }

    // TIMERS
    float spawnTimer = 0.0f;
    float survivalTimer = 0.0f;

    // DIFFICULTY MANGEMENT
    float currentSpawnInterval = EASY_SPAWN_INTERVAL;
    int currentFallingSpeed = EASY_FALLING_SPEED;

    int score = 0;
    std::string currentDifficulty = "Easy";
    Color currentDifficultyColor = EASY_DIFFICULTY_COLOR;
    GameState currentGameState{GameState::Starting};
    while (!WindowShouldClose()) {
        // GAME START
        if (currentGameState == GameState::Starting && IsKeyPressed(KEY_ENTER)) {
            currentGameState = GameState::Playing;
        }
        // GAME RESET
        if (currentGameState == GameState::GameOver && IsKeyPressed(KEY_R)) {
            currentGameState = GameState::Playing;
            enemies.clear();
            player.x = screenWidth / 2;
            player.y = screenHeight / 2;
            spawnTimer = 0;
            survivalTimer = 0;
            score = 0;
        }

        // GAME IS ACTIVE
        if (currentGameState == GameState::Playing) {
            spawnTimer += GetFrameTime();
            survivalTimer += GetFrameTime();
            score = static_cast<int>(survivalTimer * 10);

            // DIFFICULTY PICKER
            if (survivalTimer >= 0 && survivalTimer < 30) {
                currentDifficulty = "Easy";
                currentSpawnInterval = EASY_SPAWN_INTERVAL;
                currentFallingSpeed = EASY_FALLING_SPEED;
                currentDifficultyColor = EASY_DIFFICULTY_COLOR;
                particleSpeedMultiplier = 1.0f;
            } else if (survivalTimer >= 30 && survivalTimer < 90) {
                currentDifficulty = "Medium";
                currentSpawnInterval = MEDIUM_SPAWN_INTERVAL;
                currentFallingSpeed = MEDIUM_FALLING_SPEED;
                currentDifficultyColor = MEDIUM_DIFFICULTY_COLOR;
                particleSpeedMultiplier = static_cast<float>(currentFallingSpeed) / EASY_FALLING_SPEED;
            } else if (survivalTimer >= 90 && survivalTimer < 180) {
                currentDifficulty = "Hard";
                currentSpawnInterval = HARD_SPAWN_INTERVAL;
                currentFallingSpeed = HARD_FALLING_SPEED;
                currentDifficultyColor = HARD_DIFFICULTY_COLOR;
                particleSpeedMultiplier = static_cast<float>(currentFallingSpeed) / EASY_FALLING_SPEED;
            } else if (survivalTimer >= 180) {
                currentDifficulty = "Extreme";
                currentSpawnInterval = EXTREME_SPAWN_INTERVAL;
                currentFallingSpeed = EXTREME_FALLING_SPEED;
                currentDifficultyColor = EXTREME_DIFFICULTY_COLOR;
                particleSpeedMultiplier = static_cast<float>(currentFallingSpeed) / EASY_FALLING_SPEED;
            }

            // ENEMY SPAWNER
            if (spawnTimer >= currentSpawnInterval) {
                Enemy enemy = Enemy::create(currentFallingSpeed);
                enemies.push_back(enemy);
                spawnTimer = 0.0f;
            }

            // CONTROLS
            moveCircle(player, speed);

            // ENEMY FALL
            for (auto &enemy: enemies) {
                enemy.body.y += enemy.fallSpeed;
            }

            // DELETE ENEMIES
            std::erase_if(enemies, [](const Enemy &enemy) {
                return enemy.isOffScreen();
            });
        }

        // CHECK COLLISION BETWEEN PLAYER & ENEMY
        bool isPlayerHit = false;
        for (const auto &enemy: enemies) {
            if (circlesOverlap(enemy.body, player)) {
                isPlayerHit = true;
                currentGameState = GameState::GameOver;
            }
        }

        // HUD
        const char *timerText = TextFormat("%.1fs", survivalTimer);
        const int timerTextWidth = MeasureText(timerText, TEXT_FONT_SIZE);
        const int timerTextX = (screenWidth / 2 - timerTextWidth / 2);

        const char *scoreText = TextFormat("%d", score);
        const int scoreTextWidth = MeasureText(scoreText, TEXT_FONT_SIZE);
        const int scoreTextX = (screenWidth - HUD_MARGIN - HUD_PADDING - scoreTextWidth);

        // MOVE PARTICLES IN THE BACKGROUND
        for (auto &particle: particles) {
            particle.y -= particle.speed * particleSpeedMultiplier * GetFrameTime();
            if (particle.y + particle.radius < 0) {
                particle.x = GetRandomValue(0, screenWidth - particle.radius);
                particle.y = screenHeight + particle.radius;
            }
        }
        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);
        // BACKGROUND
        DrawCircleGradient({screenWidth / 2, screenHeight / 2}, 300, Fade(PLAYER_COLOR, 0.12f),
                           Fade(PLAYER_COLOR, 0.0f));
        // HORIZONTAL LINES
        for (size_t i = 0; i < screenWidth; i += 40) {
            DrawLine(i, 0, i, screenHeight, Fade(PLAYER_COLOR, 0.08f));
        }
        // VERTICAL LINES
        for (size_t i = 0; i < screenHeight; i += 40) {
            DrawLine(0, i, screenWidth, i, Fade(PLAYER_COLOR, 0.08f));
        }
        // PARTICLES
        for (const auto &particle: particles) {
            DrawCircle(particle.x, particle.y, particle.radius, Fade(PLAYER_COLOR, 0.3f));
        }

        if (currentGameState != GameState::Starting) {
            // DRAW PLAYER
            DrawCircle(player.x, player.y, static_cast<float>(player.radius + 15), PLAYER_OUTER_GLOW);
            DrawCircle(player.x, player.y, static_cast<float>(player.radius + 10), PLAYER_MIDDLE_GLOW);
            DrawCircle(player.x, player.y, static_cast<float>(player.radius + 5), PLAYER_INNER_GLOW);
            DrawCircle(player.x, player.y, static_cast<float>(player.radius), isPlayerHit ? RED : PLAYER_COLOR);
            DrawCircle(player.x, player.y, 18, isPlayerHit ? RED : PLAYER_BODY_GLOW);

            for (const auto &enemy: enemies) {
                // DRAW ENEMY
                const int trailLength{enemy.fallSpeed * 5};
                const int trailWidth{10};
                const int trailY{enemy.body.y - trailLength};
                const int trailX{enemy.body.x - trailWidth / 2};
                DrawRectangleGradientV(trailX, trailY, trailWidth, trailLength, Fade(ENEMY_COLOR, 0.0f),
                                       Fade(ENEMY_COLOR, 0.4f));
                DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius + 6), ENEMY_OUTER_GLOW);
                DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius + 3), ENEMY_INNER_GLOW);
                DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius), ENEMY_COLOR);
                DrawCircle(enemy.body.x, enemy.body.y, static_cast<float>(enemy.body.radius - 4), ENEMY_BODY_GLOW);
            }

            // HUD
            DrawRectangleRounded(GAME_STATS, 0.2f, 12, HUD_PANEL_COLOR);
            /// DIFFICULTY
            DrawText("DIFFICULTY", 40, 35, LABEL_FONT_SIZE, LABEL_COLOR);
            DrawText(currentDifficulty.c_str(), 40, 65, TEXT_FONT_SIZE, currentDifficultyColor);
            /// TIME
            DrawText("TIME", TIME_TEXT_X, 35, LABEL_FONT_SIZE, LABEL_COLOR);
            DrawText(timerText, timerTextX, 65, TEXT_FONT_SIZE, TEXT_COLOR);
            // SCORE
            DrawText("SCORE", SCORE_LABEL_X, 35, LABEL_FONT_SIZE, LABEL_COLOR);
            DrawText(scoreText, scoreTextX, 65, TEXT_FONT_SIZE, PLAYER_COLOR);

            if (currentGameState == GameState::GameOver) {
                const int gameOvertextWidth = MeasureText("GAME OVER", 40);
                const int gameOvertextX = ((GAMEOVER_PANEL_WIDTH - gameOvertextWidth) / 2) + GAMEOVER_PANEL_X;
                const int gameOvertextY = (GAMEOVER_PANEL_Y + 30);

                const int finalScoreTextWidth = MeasureText(scoreText, 60);
                const int finalScoreTextX = ((GAMEOVER_PANEL_WIDTH - finalScoreTextWidth) / 2) + GAMEOVER_PANEL_X;
                const int finalScoreTextY = (GAMEOVER_PANEL_Y + 115);

                const int finalScoreLabelWidth = MeasureText("FINAL SCORE", LABEL_FONT_SIZE);
                const int finalScoreLabelY = (GAMEOVER_PANEL_Y + 85);
                const int finalScoreLabelX = ((GAMEOVER_PANEL_WIDTH - finalScoreLabelWidth) / 2) + GAMEOVER_PANEL_X;

                const char *survivedTimeText = TextFormat("Survived %.1f seconds", survivalTimer);
                const int survivedTimeTextWidth = MeasureText(survivedTimeText, 20);
                const int survivedTimeTextX = (GAMEOVER_PANEL_WIDTH - survivedTimeTextWidth) / 2 + GAMEOVER_PANEL_X;
                const int survivedTimeTextY = (GAMEOVER_PANEL_Y + 190);

                const int restartButtonWidth = 240;
                const int restartButtonHeight = 40;
                const int restartButtonX = (GAMEOVER_PANEL_WIDTH - restartButtonWidth) / 2 + GAMEOVER_PANEL_X;
                const int restartButtonY = (GAMEOVER_PANEL_Y + 235);
                const Rectangle restartButton{restartButtonX, restartButtonY, restartButtonWidth, restartButtonHeight};

                const int rToRestartTextWidth = MeasureText("PRESS R TO RESTART", 16);
                const int rToRestartTextX = (GAMEOVER_PANEL_WIDTH - rToRestartTextWidth) / 2 + GAMEOVER_PANEL_X;
                const int rToRestartTextY = (restartButtonY + 10);

                // GAME OVER
                DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.65f));
                DrawRectangleRounded(GAME_OVER_PANEL, 0.1f, 12, HUD_PANEL_COLOR);
                DrawText("GAME OVER", gameOvertextX, gameOvertextY, 40, ENEMY_COLOR);
                DrawText("FINAL SCORE", finalScoreLabelX, finalScoreLabelY, LABEL_FONT_SIZE, LABEL_COLOR);
                DrawText(scoreText, finalScoreTextX, finalScoreTextY, 60, PLAYER_COLOR);
                DrawText(survivedTimeText, survivedTimeTextX, survivedTimeTextY, 20, TEXT_COLOR);
                DrawRectangleRounded(restartButton, 0.2f, 12, PLAYER_COLOR);
                DrawText("PRESS R TO RESTART", rToRestartTextX, rToRestartTextY, 16, BACKGROUND_COLOR);
            }
        } else {
            DrawText("SURVIVAL", screenWidth / 2 - MeasureText("SURVIVAL", 50) / 2, 100, 50, PLAYER_COLOR);
            DrawText("DODGER", screenWidth / 2 - MeasureText("DODGER", 65) / 2, 160, 65, TEXT_COLOR);
            DrawText("Dodge. Survive. Beat your score.",
                     screenWidth / 2 - MeasureText("Dodge. Survive. Beat your score.", 20) / 2, 245, 20, LABEL_COLOR);
            DrawRectangleRounded(startButton, 0.2f, 12, PLAYER_COLOR);
            DrawText("PRESS ENTER TO START", screenWidth / 2 - MeasureText("PRESS ENTER TO START", 18) / 2,
                     310 + (startButton.height - 18) / 2, 18, BACKGROUND_COLOR);
            DrawText("Move with arrow keys", screenWidth / 2 - MeasureText("Move with arrow keys", 18) / 2, 400, 18,
                     LABEL_COLOR);
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
