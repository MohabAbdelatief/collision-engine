//
//  Shapes.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "Shapes.hpp"
#include "Config.hpp"
#include <algorithm>
#include <raylib.h>
#include <utility>

std::pair<int, int> Circle::getCellCordinates(Vector2 cellPosition) {
    int validCellPositionX =
        std::clamp(static_cast<int>(cellPosition.x / cellSize), 0,
                   (screenWidth / cellSize) - 1);

    int validCellPositionY =
        std::clamp(static_cast<int>(cellPosition.y / cellSize), 0,
                   (screenHeight / cellSize) - 1);

    return {validCellPositionX, validCellPositionY};
}

std::vector<std::pair<int, int>> Circle::getOccupiedCells() const {
    std::vector<std::pair<int, int>> occupiedCells;

    std::pair<int, int> cellPosXYMin =
        getCellCordinates({static_cast<float>(this->x - this->radius),
                           static_cast<float>(this->y - this->radius)});

    std::pair<int, int> cellPosXYMax =
        getCellCordinates({static_cast<float>(this->x + this->radius),
                           static_cast<float>(this->y + this->radius)});

    for (int y = cellPosXYMin.second; y <= cellPosXYMax.second; y++) {
        for (int x = cellPosXYMin.first; x <= cellPosXYMax.first; x++) {
            occupiedCells.push_back({x, y});
        }
    }

    return occupiedCells;
}
