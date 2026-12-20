//
//  Controls.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "Controls.hpp"
#include "Config.hpp"

// MARK: - CONTROLS
void movePolygon(Polygon &polygon, const int speed) {
    if (IsKeyDown(KEY_A)) {
        for (auto &point : polygon.points) {
            point.x -= speed;
        }
    }
    if (IsKeyDown(KEY_D)) {
        for (auto &point : polygon.points) {
            point.x += speed;
        }
    }
    if (IsKeyDown(KEY_W)) {
        for (auto &point : polygon.points) {
            point.y -= speed;
        }
    }
    if (IsKeyDown(KEY_S)) {
        for (auto &point : polygon.points) {
            point.y += speed;
        }
    }
}

void moveCircle(Circle &circle, const int speed) {
    if (IsKeyDown(KEY_LEFT)) {
        circle.x -= speed;
        if (circle.x - circle.radius <= 0) {
            circle.x = 0 + circle.radius;
        }
    }
    if (IsKeyDown(KEY_RIGHT)) {
        circle.x += speed;
        if (circle.x + circle.radius >= screenWidth) {
            circle.x = screenWidth - circle.radius;
        }
    }
    if (IsKeyDown(KEY_UP)) {
        circle.y -= speed;
        if (circle.y - circle.radius <= 0) {
            circle.y = 0 + circle.radius;
        }
    }
    if (IsKeyDown(KEY_DOWN)) {
        circle.y += speed;
        if (circle.y + circle.radius >= screenHeight) {
            circle.y = screenHeight - circle.radius;
        }
    }
}
