#include "DodgerRender.hpp"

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


void drawCenteredText(const char *text, int y, int fontSize, Color color) {
    int x = screenWidth / 2 - MeasureText(text, fontSize) / 2;
    DrawText(text, x, y, fontSize, color);
}

void drawBackground(const std::vector<Particle> &particles) {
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
}

void drawPlayer(const Circle &player, bool isPlayerHit) {
    // DRAW PLAYER
    DrawCircle(player.x, player.y, static_cast<float>(player.radius + 15), PLAYER_OUTER_GLOW);
    DrawCircle(player.x, player.y, static_cast<float>(player.radius + 10), PLAYER_MIDDLE_GLOW);
    DrawCircle(player.x, player.y, static_cast<float>(player.radius + 5), PLAYER_INNER_GLOW);
    DrawCircle(player.x, player.y, static_cast<float>(player.radius),
               isPlayerHit ? RED : PLAYER_COLOR);
    DrawCircle(player.x, player.y, 18, isPlayerHit ? RED : PLAYER_BODY_GLOW);
}

void drawEnemies(const std::vector<Enemy> &enemies) {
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
}

void drawStartScreen() {
    drawCenteredText("SURVIVAL", 100, 50, PLAYER_COLOR);
    drawCenteredText("DODGER", 160, 65, TEXT_COLOR);
    drawCenteredText("Dodge. Survive. Beat your score.", 245, 20, LABEL_COLOR);

    DrawRectangleRounded(startButton, 0.2f, 12, PLAYER_COLOR);
    drawCenteredText("PRESS ENTER TO START", 310 + (startButton.height - 18) / 2, 18, BACKGROUND_COLOR);
    drawCenteredText("Move with arrow keys", 400, 18, LABEL_COLOR);
}

void drawGameOver(int score, float survivalTimer) {
    const char *scoreText = TextFormat("%d", score);
    const char *survivedTimeText = TextFormat("Survived %.1f seconds", survivalTimer);
    const int restartButtonWidth = 240;
    const int restartButtonHeight = 40;
    const int restartButtonX = (GAMEOVER_PANEL_WIDTH - restartButtonWidth) / 2 + GAMEOVER_PANEL_X;
    const int restartButtonY = (GAMEOVER_PANEL_Y + 235);
    const Rectangle restartButton{restartButtonX, restartButtonY, restartButtonWidth, restartButtonHeight};

    // GAME OVER
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.65f));
    DrawRectangleRounded(GAME_OVER_PANEL, 0.1f, 12, HUD_PANEL_COLOR);
    drawCenteredText("GAME OVER", GAMEOVER_PANEL_Y + 30, 40, ENEMY_COLOR);
    drawCenteredText("FINAL SCORE", GAMEOVER_PANEL_Y + 85, LABEL_FONT_SIZE, LABEL_COLOR);
    drawCenteredText(scoreText, GAMEOVER_PANEL_Y + 115, 60, PLAYER_COLOR);
    drawCenteredText(survivedTimeText, GAMEOVER_PANEL_Y + 190, 20, TEXT_COLOR);
    DrawRectangleRounded(restartButton, 0.2f, 12, PLAYER_COLOR);
    drawCenteredText("PRESS R TO RESTART", restartButtonY + 10, 16, BACKGROUND_COLOR);
}

void drawHUD(const Difficulty &currentLevel, int score, float survivalTimer) {
    constexpr Rectangle GAME_STATS{HUD_MARGIN, HUD_MARGIN, screenWidth - (HUD_MARGIN * 2), 100};
    const int SCORE_LABEL_WIDTH{MeasureText("SCORE", LABEL_FONT_SIZE)};
    const int SCORE_LABEL_X{screenWidth - HUD_MARGIN - HUD_PADDING - SCORE_LABEL_WIDTH};
    const char *timerText = TextFormat("%.1fs", survivalTimer);
    const char *scoreText = TextFormat("%d", score);
    const int scoreTextWidth = MeasureText(scoreText, TEXT_FONT_SIZE);
    const int scoreTextX = (screenWidth - HUD_MARGIN - HUD_PADDING - scoreTextWidth);

    // HUD
    DrawRectangleRounded(GAME_STATS, 0.2f, 12, HUD_PANEL_COLOR);
    /// DIFFICULTY
    DrawText("DIFFICULTY", 40, 35, LABEL_FONT_SIZE, LABEL_COLOR);
    DrawText(currentLevel.name.c_str(), 40, 65, TEXT_FONT_SIZE, currentLevel.color);
    /// TIME
    drawCenteredText("TIME", 35, LABEL_FONT_SIZE, LABEL_COLOR);
    drawCenteredText(timerText, 65, TEXT_FONT_SIZE, TEXT_COLOR);
    // SCORE
    DrawText("SCORE", SCORE_LABEL_X, 35, LABEL_FONT_SIZE, LABEL_COLOR);
    DrawText(scoreText, scoreTextX, 65, TEXT_FONT_SIZE, PLAYER_COLOR);
}
