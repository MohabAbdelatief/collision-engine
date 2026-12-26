#include <raylib.h>
#include "Config.hpp"
#include "Shapes.hpp"
#include "Controls.hpp"
#include <vector>
#include "Collision.hpp"
#include <string>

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

struct Difficulty {
    std::string name;
    Color color;
    float spawnInterval;
    int fallingSpeed;
};

constexpr Difficulty easy{"Easy", {74, 222, 128, 255}, 0.25f, 5};
constexpr Difficulty medium{"Medium", {251, 191, 36, 255}, 0.20f, 8};
constexpr Difficulty hard{"Hard", {251, 146, 60, 255}, 0.12f, 9};
constexpr Difficulty extreme{"Extreme", {244, 63, 94, 255}, 0.08f, 12};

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

struct Game {
    Circle player{screenWidth / 2, screenHeight / 2, PLAYER_RADIUS};
    std::vector<Enemy> enemies;
    float spawnTimer = 0.0f;
    float survivalTimer = 0.0f;
    Difficulty currentLevel = easy;
    int score = 0;
    GameState currentGameState{GameState::Starting};
};


int main() {
    InitWindow(screenWidth, screenHeight, "Dodger");
    SetTargetFPS(FPS);

    constexpr Rectangle GAME_STATS{HUD_MARGIN, HUD_MARGIN, screenWidth - (HUD_MARGIN * 2), 100};
    const int TIME_TEXT_WIDTH{MeasureText("TIME", LABEL_FONT_SIZE)};
    const int TIME_TEXT_X{(screenWidth / 2) - (TIME_TEXT_WIDTH / 2)};

    const int SCORE_LABEL_WIDTH{MeasureText("SCORE", LABEL_FONT_SIZE)};
    const int SCORE_LABEL_X{screenWidth - HUD_MARGIN - HUD_PADDING - SCORE_LABEL_WIDTH};

    Game game;
    std::vector<Particle> particles;

    for (size_t i = 0; i < 40; i++) {
        Particle particle;
        particle.x = GetRandomValue(0, screenWidth);
        particle.y = GetRandomValue(0, screenHeight);
        particle.radius = GetRandomValue(1, 3);
        particle.speed = GetRandomValue(10, 30);
        particles.push_back(particle);
    }

    // DIFFICULTY MANGEMENT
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

            if (game.survivalTimer >= 0 && game.survivalTimer < 30) {
                game.currentLevel = easy;
            } else if (game.survivalTimer >= 30 && game.survivalTimer < 90) {
                game.currentLevel = medium;
            } else if (game.survivalTimer >= 90 && game.survivalTimer < 180) {
                game.currentLevel = hard;
            } else if (game.survivalTimer >= 180) {
                game.currentLevel = extreme;
            }
            particleSpeedMultiplier = static_cast<float>(game.currentLevel.fallingSpeed) / easy.fallingSpeed;

            // ENEMY SPAWNER
            if (game.spawnTimer >= game.currentLevel.spawnInterval) {
                Enemy enemy = Enemy::create(game.currentLevel.fallingSpeed);
                game.enemies.push_back(enemy);
                game.spawnTimer = 0.0f;
            }

            // CONTROLS
            moveCircle(game.player, speed);

            // ENEMY FALL
            for (auto &enemy: game.enemies) {
                enemy.body.y += enemy.fallSpeed;
            }

            // DELETE ENEMIES
            std::erase_if(game.enemies, [](const Enemy &enemy) {
                return enemy.isOffScreen();
            });
        }

        // CHECK COLLISION BETWEEN PLAYER & ENEMY
        bool isPlayerHit = false;
        for (const auto &enemy: game.enemies) {
            if (circlesOverlap(enemy.body, game.player)) {
                isPlayerHit = true;
                game.currentGameState = GameState::GameOver;
            }
        }

        // HUD
        const char *timerText = TextFormat("%.1fs", game.survivalTimer);
        const int timerTextWidth = MeasureText(timerText, TEXT_FONT_SIZE);
        const int timerTextX = (screenWidth / 2 - timerTextWidth / 2);

        const char *scoreText = TextFormat("%d", game.score);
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
        // VERTICAL LINES
        for (size_t i = 0; i < screenWidth; i += 40) {
            DrawLine(i, 0, i, screenHeight, Fade(PLAYER_COLOR, 0.08f));
        }
        // HORIZONTAL LINES
        for (size_t i = 0; i < screenHeight; i += 40) {
            DrawLine(0, i, screenWidth, i, Fade(PLAYER_COLOR, 0.08f));
        }
        // PARTICLES
        for (const auto &particle: particles) {
            DrawCircle(particle.x, particle.y, particle.radius, Fade(PLAYER_COLOR, 0.3f));
        }

        if (game.currentGameState != GameState::Starting) {
            // DRAW PLAYER
            DrawCircle(game.player.x, game.player.y, static_cast<float>(game.player.radius + 15), PLAYER_OUTER_GLOW);
            DrawCircle(game.player.x, game.player.y, static_cast<float>(game.player.radius + 10), PLAYER_MIDDLE_GLOW);
            DrawCircle(game.player.x, game.player.y, static_cast<float>(game.player.radius + 5), PLAYER_INNER_GLOW);
            DrawCircle(game.player.x, game.player.y, static_cast<float>(game.player.radius),
                       isPlayerHit ? RED : PLAYER_COLOR);
            DrawCircle(game.player.x, game.player.y, 18, isPlayerHit ? RED : PLAYER_BODY_GLOW);

            for (const auto &enemy: game.enemies) {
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
            DrawText(game.currentLevel.name.c_str(), 40, 65, TEXT_FONT_SIZE, game.currentLevel.color);
            /// TIME
            DrawText("TIME", TIME_TEXT_X, 35, LABEL_FONT_SIZE, LABEL_COLOR);
            DrawText(timerText, timerTextX, 65, TEXT_FONT_SIZE, TEXT_COLOR);
            // SCORE
            DrawText("SCORE", SCORE_LABEL_X, 35, LABEL_FONT_SIZE, LABEL_COLOR);
            DrawText(scoreText, scoreTextX, 65, TEXT_FONT_SIZE, PLAYER_COLOR);

            if (game.currentGameState == GameState::GameOver) {
                const int gameOvertextWidth = MeasureText("GAME OVER", 40);
                const int gameOvertextX = ((GAMEOVER_PANEL_WIDTH - gameOvertextWidth) / 2) + GAMEOVER_PANEL_X;
                const int gameOvertextY = (GAMEOVER_PANEL_Y + 30);

                const int finalScoreTextWidth = MeasureText(scoreText, 60);
                const int finalScoreTextX = ((GAMEOVER_PANEL_WIDTH - finalScoreTextWidth) / 2) + GAMEOVER_PANEL_X;
                const int finalScoreTextY = (GAMEOVER_PANEL_Y + 115);

                const int finalScoreLabelWidth = MeasureText("FINAL SCORE", LABEL_FONT_SIZE);
                const int finalScoreLabelY = (GAMEOVER_PANEL_Y + 85);
                const int finalScoreLabelX = ((GAMEOVER_PANEL_WIDTH - finalScoreLabelWidth) / 2) + GAMEOVER_PANEL_X;

                const char *survivedTimeText = TextFormat("Survived %.1f seconds", game.survivalTimer);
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
