//
//  SpatialGrid.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef SpatialGrid_hpp
#define SpatialGrid_hpp

#include <set>
#include <stdio.h>
#include <vector>
#include "Shapes.hpp"
struct Cell {
    std::vector<int> circleIDs;

    std::vector<std::pair<int, int>> getCandidatePairs() const;
};
struct SpatialGrid {
    int rows;
    int cols;
    std::vector<Cell> gridCells;

    static SpatialGrid initializeSpatialGrid();

    int getCellIndex(int x, int y) const;

    void registerCircle(int circleID, const Circle &circle);

    void clearGrid();

    void rebuildGrid(const std::vector<Circle> &circles);

    void drawCellOccupancy() const;

    std::set<std::pair<int, int>> getAllCandidatePairs() const;
};
#endif /* SpatialGrid_hpp */
