#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include "Config.hpp"
#include "Shapes.hpp"


struct Particle {
    float x;
    float y;
    float radius;
    float speed;
};

enum class GameState {
    Starting, Playing, GameOver
};

constexpr int ENEMY_RADIUS = 10;
constexpr int PLAYER_RADIUS = 25;
constexpr int PLAY_AREA_TOP = 120;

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

Difficulty getDifficulty(float survivalTimer);

void spawnEnemies(Game &game);

void updateEnemies(std::vector<Enemy> &enemies);

bool checkPlayerHit(const Circle &player, const std::vector<Enemy> &enemies);

std::vector<Particle> createParticles();

void moveParticles(std::vector<Particle> &particles, float particleSpeedMultiplier);

void keepPlayerBelowHUD(Circle &player);
