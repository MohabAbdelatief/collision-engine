//
//  Render.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef Render_hpp
#define Render_hpp

#include "Shapes.hpp"   // Circle, Box, Polygon
#include <raylib.h>     // Color
#include <set>
#include <vector>
// MARK: - RENDER
void drawSpatialGrid();

// MARK: - DRAW FUNCTIONS
void drawPolygon(const Polygon &polygon, const Color &polygonColor);

void drawCircleInteractiveBoundaries(const Circle &circle, const Box &box);

void drawGeneratedRandomCircles(const std::vector<Circle> &circles,
                                const std::set<int> &collidingCircleIDs);
void drawCollisionStatistics(int bruteForceChecks, int gridChecks,
                             size_t actualCollisions, double reductionRate,
                             bool verificationPassed);

#endif /* Render_hpp */
