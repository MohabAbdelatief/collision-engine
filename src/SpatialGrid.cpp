//
//  SpatialGrid.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "SpatialGrid.hpp"
#include "Config.hpp"
#include <raylib.h>
#include <string>
#include <algorithm>
std::vector<std::pair<int, int>> Cell::getCandidatePairs() const {
    std::vector<std::pair<int, int>> candidatePairs;
    for (size_t i = 0; i < circleIDs.size(); i++) {
        for (size_t j = i + 1; j < circleIDs.size(); j++) {
            const int firstID{circleIDs[i]};
            const int secondID{circleIDs[j]};
            const int maxID{std::max(firstID, secondID)};
            const int minID{std::min(firstID, secondID)};
            candidatePairs.push_back({minID, maxID});
        }
    }

    return candidatePairs;
}

SpatialGrid SpatialGrid::initializeSpatialGrid() {
    SpatialGrid spatialGrid;
    spatialGrid.cols = screenWidth / cellSize;
    spatialGrid.rows = screenHeight / cellSize;
    spatialGrid.gridCells.resize(spatialGrid.rows * spatialGrid.cols);
    return spatialGrid;
}

int SpatialGrid::getCellIndex(int x, int y) const { return (y * this->cols) + x; }

void SpatialGrid::registerCircle(int circleID, const Circle &circle) {
    const std::vector<std::pair<int, int>> occupiedCells{
        circle.getOccupiedCells()};

    for (const auto &occupiedCell : occupiedCells) {
        const int cellIndex{
            this->getCellIndex(occupiedCell.first, occupiedCell.second)};
        this->gridCells[cellIndex].circleIDs.push_back(circleID);
    }
}

void SpatialGrid::clearGrid() {
    for (auto &cell : gridCells) {
        cell.circleIDs.clear();
    }
}

void SpatialGrid::rebuildGrid(const std::vector<Circle> &circles) {
    clearGrid();
    for (size_t i = 0; i < circles.size(); i++) {
        registerCircle(static_cast<int>(i), circles[i]);
    }
}

void SpatialGrid::drawCellOccupancy() const {
    for (size_t i = 0; i < gridCells.size(); i++) {
        size_t occupyCount{gridCells[i].circleIDs.size()};
        std::string occupyCountSTR{std::to_string(occupyCount)};
        const char *occupyCountCHR{occupyCountSTR.c_str()};
        int padding{5};
        int xCoordinate{static_cast<int>(i) % (this->cols)};
        int yCoordinate{static_cast<int>(i) / (this->cols)};
        int pixelX{xCoordinate * cellSize};
        int pixelY{yCoordinate * cellSize};

        DrawText(occupyCountCHR, pixelX + padding, pixelY + padding, 20,
                 ORANGE);
    }
}

std::set<std::pair<int, int>> SpatialGrid::getAllCandidatePairs() const {
    std::set<std::pair<int, int>> gridCandidatePairs;

    for (const auto &cell : gridCells) {
        std::vector<std::pair<int, int>> currentCellCandidatePairs;
        currentCellCandidatePairs = cell.getCandidatePairs();
        gridCandidatePairs.insert(currentCellCandidatePairs.begin(),
                                  currentCellCandidatePairs.end());
    }
    return gridCandidatePairs;
}
