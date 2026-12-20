//
//  Collision.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "Collision.hpp"
#include <vector>
// MARK: - SEPARATING AXIS THEOREM
Vector2 getNormal(const Vector2 &firstPoint, const Vector2 &secondPoint) {
    Vector2 edgeVector;
    edgeVector.x = secondPoint.x - firstPoint.x;
    edgeVector.y = secondPoint.y - firstPoint.y;

    Vector2 normalEdge;
    normalEdge.x = -edgeVector.y;
    normalEdge.y = edgeVector.x;

    return normalEdge;
}
Projection projectPolygon(const Polygon &polygon, const Vector2 &axis) {
    std::vector<float> pointsDotProduct;
    Projection projection;
    for (const auto &point : polygon.points) {
        pointsDotProduct.push_back((point.x * axis.x) + (point.y * axis.y));
    }
    projection.min =
        *std::min_element(pointsDotProduct.begin(), pointsDotProduct.end());

    projection.max =
        *std::max_element(pointsDotProduct.begin(), pointsDotProduct.end());

    return projection;
}

bool projectionsOverlap(const Projection &polygonProjectionOne,
                        const Projection &polygonProjectionTwo) {
    if (polygonProjectionOne.max < polygonProjectionTwo.min ||
        polygonProjectionTwo.max < polygonProjectionOne.min) {
        return false;
    }
    return true;
}
bool polygonsOverlap(const Polygon &polygonOne, const Polygon &polygonTwo) {
    Vector2 firstPoint;
    Vector2 secondPoint;
    Vector2 normalEdge;

    Projection projectionOne;
    Projection projectionTwo;
    bool isProjectionOverlap;

    for (size_t i = 0; i < polygonOne.points.size(); i++) {
        firstPoint = polygonOne.points[i];
        if (i != polygonOne.points.size() - 1) {
            secondPoint = polygonOne.points[i + 1];
        } else {
            secondPoint = polygonOne.points[0];
        }
        normalEdge = getNormal(firstPoint, secondPoint);
        projectionOne = projectPolygon(polygonOne, normalEdge);
        projectionTwo = projectPolygon(polygonTwo, normalEdge);

        isProjectionOverlap = projectionsOverlap(projectionOne, projectionTwo);

        if (!isProjectionOverlap) {
            return false;
        }
    }

    for (size_t i = 0; i < polygonTwo.points.size(); i++) {
        firstPoint = polygonTwo.points[i];
        if (i != polygonTwo.points.size() - 1) {
            secondPoint = polygonTwo.points[i + 1];
        } else {
            secondPoint = polygonTwo.points[0];
        }
        normalEdge = getNormal(firstPoint, secondPoint);
        projectionOne = projectPolygon(polygonOne, normalEdge);
        projectionTwo = projectPolygon(polygonTwo, normalEdge);

        isProjectionOverlap = projectionsOverlap(projectionOne, projectionTwo);

        if (!isProjectionOverlap) {
            return false;
        }
    }
    return true;
}
