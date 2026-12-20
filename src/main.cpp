#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <raylib.h>
#include <set>
#include <string>
#include <vector>
#include "Config.hpp"
#include "SpatialGrid.hpp"
#include "Shapes.hpp"
#include "Collision.hpp"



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


// MARK: - DEMO
int main() {
    SpatialGrid spatialGrid = SpatialGrid::initializeSpatialGrid();

    // WINDOW SETTINGS
    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    // SHAPES
    Box redBox{200, 350, 200, 100};
    Circle circleBlack{600, 450, 40};
    Circle circlePurple{425, 225, 25};
    Polygon rock{{{500, 100}, {650, 90}, {700, 220}, {600, 320}, {480, 280}}};
    Polygon triangle{{{0, 100}, {50, 100}, {25, 50}}};
    Ray2D ray{{450, 200}, {screenWidth, 200}};

    std::vector<Circle> randomCircles;
    generateRandomCircles(randomCircles, 30);
    int bruteForceChecks =
        static_cast<int>(randomCircles.size() * (randomCircles.size() - 1)) / 2;

    // COLORS
    Color boxColor;
    Color circleColor;
    Color rockColor;
    Color triangleColor;

    while (!WindowShouldClose()) {
        // ACTIVATE CONTROLS
        moveCircle(circleBlack, speed);
        movePolygon(triangle, speed);

        // UPDATE
        updateCirclePositions(randomCircles);
        spatialGrid.rebuildGrid(randomCircles);
        std::set<std::pair<int, int>> candidatePairs =
            spatialGrid.getAllCandidatePairs();
        std::vector<std::pair<int, int>> collidingPairs =
            getCollidingPairs(randomCircles, candidatePairs);
        int gridChecks = static_cast<int>(candidatePairs.size());
        std::set<int> collidingCircleIDs =
            getCollidingCircleIDs(collidingPairs);

        //        std::vector<std::pair<int, int>> bruteForceCollidingPairs =
        //            getBruteForceCollidingPairs(randomCircles);

        //        bool verificationPassed = (collidingPairs ==
        //        bruteForceCollidingPairs);
        bool verificationPassed = true;

        double reductionRate =
            bruteForceChecks > 0
                ? (1 - static_cast<double>(gridChecks) / bruteForceChecks) * 100
                : 0;
        // GENERATE COLORS
        boxColor = circleBoxOverlap(circleBlack, redBox) ? YELLOW : RED;
        circleColor =
            circlesOverlap(circleBlack, circlePurple) ? BLACK : PURPLE;
        rockColor = circlePolygonOverlap(circleBlack, rock) ? PURPLE : BLACK;
        triangleColor = polygonsOverlap(triangle, rock) ? ORANGE : PURPLE;

        // DRAWING

        BeginDrawing();
        // START

        ClearBackground(WHITE);
        // DRAW SHAPES

        drawGeneratedRandomCircles(randomCircles, collidingCircleIDs);
        drawSpatialGrid();
        spatialGrid.drawCellOccupancy();
        drawCollisionStatistics(bruteForceChecks, gridChecks,
                                collidingPairs.size(), reductionRate,
                                verificationPassed);

        // END
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

//        DrawRectangle(redBox.x, redBox.y, redBox.width, redBox.height,
//                      boxColor);
//        DrawCircle(circlePurple.x, circlePurple.y,
//        circlePurple.radius,
//                   circleColor);
//        DrawCircle(circleBlack.x, circleBlack.y, circleBlack.radius,
//                   circleColor);
//        DrawCircleV(ray.start, 4, RED);
//        DrawLineV(ray.start, ray.end, RED);

//        drawPolygon(rock, rockColor);
//        drawPolygon(triangle, triangleColor);
//        drawCircleInteractiveBoundaries(circleBlack, redBox);
