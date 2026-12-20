//
//  Collision.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef Collision_hpp
#define Collision_hpp

#include "Shapes.hpp"
#include <raylib.h>
#include <set>
#include <stdio.h>

// MARK: - SEPARATING AXIS THEOREM
Vector2 getNormal(const Vector2 &firstPoint, const Vector2 &secondPoint);
Projection projectPolygon(const Polygon &polygon, const Vector2 &axis);

bool projectionsOverlap(const Projection &polygonProjectionOne,
                        const Projection &polygonProjectionTwo);

bool polygonsOverlap(const Polygon &polygonOne, const Polygon &polygonTwo);

bool circlesOverlap(const Circle &circleA, const Circle &circleB);

std::vector<std::pair<int, int>>
getCollidingPairs(const std::vector<Circle> &circles,
                  const std::set<std::pair<int, int>> &candidatePairs);
std::set<int>
getCollidingCircleIDs(const std::vector<std::pair<int, int>> &collidingPairs);

bool boxesOverlap(const Box &boxA, const Box &boxB);

bool pointInBox(double x, double y, const Box &box);

bool circleBoxOverlap(const Circle &circle, const Box &box);

bool pointInPolygon(const Vector2 &point, const Polygon &polygon);

bool circlePolygonOverlap(const Circle &circle, const Polygon &polygon);

std::vector<std::pair<int, int>>
getBruteForceCollidingPairs(const std::vector<Circle> &circles);

#endif /* Collision_hpp */
