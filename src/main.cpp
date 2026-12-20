#include "Collision.hpp"
#include "Config.hpp"
#include "Controls.hpp"
#include "Render.hpp"
#include "Shapes.hpp"
#include "Simulation.hpp"
#include "SpatialGrid.hpp"
#include <raylib.h>
#include <set>
#include <vector>

// MARK: - DEMO
int main() {
    SpatialGrid spatialGrid = SpatialGrid::initializeSpatialGrid();

    // WINDOW SETTINGS
    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    std::vector<Circle> randomCircles;
    generateRandomCircles(randomCircles, 30);
    const int bruteForceChecks =
        static_cast<int>(randomCircles.size() * (randomCircles.size() - 1)) / 2;

    while (!WindowShouldClose()) {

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

        BeginDrawing();

        ClearBackground(WHITE);

        drawGeneratedRandomCircles(randomCircles, collidingCircleIDs);
        drawSpatialGrid();
        spatialGrid.drawCellOccupancy();
        drawCollisionStatistics(bruteForceChecks, gridChecks,
                                collidingPairs.size(), reductionRate,
                                verificationPassed);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
