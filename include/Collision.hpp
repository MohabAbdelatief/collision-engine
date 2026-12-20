//
//  Collision.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef Collision_hpp
#define Collision_hpp

#include <stdio.h>
#include <raylib.h>
#include "Shapes.hpp"
// MARK: - SEPARATING AXIS THEOREM
Vector2 getNormal(const Vector2 &firstPoint, const Vector2 &secondPoint);
Projection projectPolygon(const Polygon &polygon, const Vector2 &axis);

bool projectionsOverlap(const Projection &polygonProjectionOne,
                        const Projection &polygonProjectionTwo);

bool polygonsOverlap(const Polygon &polygonOne, const Polygon &polygonTwo);

#endif /* Collision_hpp */
