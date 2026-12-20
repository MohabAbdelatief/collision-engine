//
//  Simulation.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//


#include "Simulation.hpp"
#include "Config.hpp"   // screenWidth, screenHeight
#include <raylib.h>     // GetRandomValue


void generateRandomCircles(std::vector<Circle> &circles, size_t amount) {
    for (size_t i = 0; i < amount; i++) {
        // PROPERTIES
        const int radius = 15;
        int randomPosX = GetRandomValue(radius, screenWidth - radius);
        int randomPosY = GetRandomValue(radius, screenHeight - radius);
        int randomVelocityX = GetRandomValue(-3, 3);
        int randomVelocityY = GetRandomValue(-3, 3);

        // NEW CIRCLE
        Circle circle;
        circle.radius = radius;
        circle.x = randomPosX;
        circle.y = randomPosY;
        if (randomVelocityX == 0 && randomVelocityY == 0) {
            randomVelocityX = 1;
        }
        circle.xVelocity = randomVelocityX;
        circle.yVelocity = randomVelocityY;
        // ADD CIRCLE TO VECTOR
        circles.push_back(circle);
    }
}
void updateCirclePositions(std::vector<Circle> &circles) {
    for (auto &circle : circles) {
        circle.x += circle.xVelocity;
        circle.y += circle.yVelocity;

        if (circle.x - circle.radius <= 0) {
            circle.x = 0 + circle.radius;
            circle.xVelocity = -circle.xVelocity;
        } else if (circle.x + circle.radius >= screenWidth) {
            circle.x = screenWidth - circle.radius;
            circle.xVelocity = -circle.xVelocity;
        }
        if (circle.y + circle.radius >= screenHeight) {
            circle.y = screenHeight - circle.radius;
            circle.yVelocity = -circle.yVelocity;
        } else if (circle.y - circle.radius <= 0) {
            circle.y = 0 + circle.radius;
            circle.yVelocity = -circle.yVelocity;
        }
    }
}
