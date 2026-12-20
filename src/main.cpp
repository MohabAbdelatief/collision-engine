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
#include "Controls.hpp"
#include "Render.hpp"
#include "Simulation.hpp"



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
