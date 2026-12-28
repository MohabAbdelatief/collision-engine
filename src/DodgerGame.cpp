#include "DodgerGame.hpp"
#include "Collision.hpp"

Difficulty getDifficulty(float survivalTimer) {
    if (survivalTimer < 30) {
        return easy;
    } else if (survivalTimer >= 30 && survivalTimer < 90) {
        return medium;
    } else if (survivalTimer >= 90 && survivalTimer < 180) {
        return hard;
    } else {
        return extreme;
    }
}


void spawnEnemies(Game &game) {
    if (game.spawnTimer >= game.currentLevel.spawnInterval) {
        Enemy enemy = Enemy::create(game.currentLevel.fallingSpeed);
        game.enemies.push_back(enemy);
        game.spawnTimer -= game.currentLevel.spawnInterval;
    }
}

void updateEnemies(std::vector<Enemy> &enemies) {
    for (auto &enemy: enemies) {
        enemy.body.y += enemy.fallSpeed;
    }

    // DELETE ENEMIES
    std::erase_if(enemies, [](const Enemy &enemy) {
        return enemy.isOffScreen();
    });
}

bool checkPlayerHit(const Circle &player, const std::vector<Enemy> &enemies) {
    for (const auto &enemy: enemies) {
        if (circlesOverlap(enemy.body, player)) {
            return true;
        }
    }
    return false;
}

std::vector<Particle> createParticles() {
    std::vector<Particle> particles;

    for (size_t i = 0; i < 40; i++) {
        Particle particle;
        particle.x = GetRandomValue(0, screenWidth);
        particle.y = GetRandomValue(0, screenHeight);
        particle.radius = GetRandomValue(1, 3);
        particle.speed = GetRandomValue(10, 30);
        particles.push_back(particle);
    }

    return particles;
}

void moveParticles(std::vector<Particle> &particles, float particleSpeedMultiplier) {
    for (auto &particle: particles) {
        particle.y -= particle.speed * particleSpeedMultiplier * GetFrameTime();
        if (particle.y + particle.radius < 0) {
            particle.x = GetRandomValue(0, screenWidth - particle.radius);
            particle.y = screenHeight + particle.radius;
        }
    }
}

void keepPlayerBelowHUD(Circle &player) {
    if (player.y - player.radius <= PLAY_AREA_TOP) {
        player.y = PLAY_AREA_TOP + player.radius;
    }
}
