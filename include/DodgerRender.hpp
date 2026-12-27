#pragma once
#include <vector>
#include "DodgerGame.hpp"

void drawBackground(const std::vector<Particle> &particles);

void drawPlayer(const Circle &player, bool isPlayerHit);

void drawEnemies(const std::vector<Enemy> &enemies);

void drawStartScreen();

void drawGameOver(int score, float survivalTimer);

void drawHUD(const Difficulty &currentLevel, int score, float survivalTimer);
