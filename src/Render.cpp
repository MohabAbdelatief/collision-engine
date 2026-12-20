//
//  Render.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "Render.hpp"
#include "Collision.hpp"  // pointInBox
#include "Config.hpp"     // screenWidth, screenHeight, cellSize
#include <cmath>          // std::cos, std::sin
#include <format>         // std::format
#include <string>         // std::string, std::to_string

// MARK: - RENDER
void drawSpatialGrid() {
    // DRAW VERTICAL LINES
    for (int i = 0; i < screenHeight; i += cellSize) {
        DrawLine(0, i, screenWidth, i, GRAY);
    }
    // DRAW HORIZONTAL LINES
    for (int j = 0; j < screenWidth; j += cellSize) {
        DrawLine(j, 0, j, screenHeight, GRAY);
    }
}

// MARK: - DRAW FUNCTIONS
void drawPolygon(const Polygon &polygon, const Color &polygonColor) {
    for (size_t i = 0; i < polygon.points.size(); i++) {
        if (i != polygon.points.size() - 1) {
            DrawLineV(polygon.points[i], polygon.points[i + 1], polygonColor);
        } else {
            DrawLineV(polygon.points[i], polygon.points[0], polygonColor);
        }
    }
}

void drawCircleInteractiveBoundaries(const Circle &circle, const Box &box) {
    for (int angle = 0; angle < 360; angle += 15) {
        double dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        double dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        Color dotColor = pointInBox(dotX, dotY, box) ? BLUE : ORANGE;
        DrawCircle(dotX, dotY, 4, dotColor);
    }
}

void drawGeneratedRandomCircles(const std::vector<Circle> &circles,
                                const std::set<int> &collidingCircleIDs) {
    for (size_t i = 0; i < circles.size(); i++) {
        if (collidingCircleIDs.contains(static_cast<int>(i))) {
            DrawCircle(circles[i].x, circles[i].y, circles[i].radius, ORANGE);
        } else {
            DrawCircle(circles[i].x, circles[i].y, circles[i].radius, BLUE);
        }
    }
}
void drawCollisionStatistics(int bruteForceChecks, int gridChecks,
                             size_t actualCollisions, double reductionRate,
                             bool verificationPassed) {
    std::string bruteForceText{"Brute Force Checks: " +
                               std::to_string(bruteForceChecks)};
    std::string gridChecksText{"Spatial Grid Checks: " +
                               std::to_string(gridChecks)};
    std::string actualCollisionText{"Actual Collisions: " +
                                    std::to_string(actualCollisions)};
    std::string reductionRateText{
        (std::format("Reduction Rate: {:.2f}", reductionRate)) + "%"};

    std::string verificationText{std::string("Verification: ") +
                                 (verificationPassed ? "PASSED" : "FAILED")};
    DrawText(bruteForceText.c_str(), 10, 10, 20, BLACK);
    DrawText(gridChecksText.c_str(), 10, 35, 20, BLACK);
    DrawText(actualCollisionText.c_str(), 10, 60, 20, BLACK);
    DrawText(reductionRateText.c_str(), 10, 85, 20, DARKGREEN);
    DrawText(verificationText.c_str(), 10, 110, 20,
             (verificationPassed ? DARKGREEN : RED));
}
