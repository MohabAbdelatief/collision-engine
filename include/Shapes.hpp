//
//  Shapes.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef Shapes_hpp
#define Shapes_hpp

#include <stdio.h>
#include <vector>
#include <raylib.h>
#include <utility>

struct Circle {
    int x, y, radius, xVelocity, yVelocity;

    static std::pair<int, int> getCellCordinates(Vector2 cellPosition);

    std::vector<std::pair<int, int>> getOccupiedCells() const;
};
struct Box {
    int x, y, width, height;
};
struct Polygon {
    std::vector<Vector2> points;
};
struct Ray2D {
    Vector2 start;
    Vector2 end;
};
struct Projection {
    float min, max;
};
#endif /* Shapes_hpp */
