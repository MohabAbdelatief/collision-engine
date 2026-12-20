//
//  Collision.cpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#include "Collision.hpp"
#include <vector>
#include <set>
#include <cmath>
#include <algorithm>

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

// MARK: - Collision Detection
bool circlesOverlap(const Circle &circleA, const Circle &circleB) {
    // Pythagoras Theorem
    const int dx = circleB.x - circleA.x, dy = circleB.y - circleA.y;
    double distance = std::sqrt(std::pow(dx, 2) + std::pow(dy, 2));
    return (distance <= circleA.radius + circleB.radius);
}
std::vector<std::pair<int, int>>
getCollidingPairs(const std::vector<Circle> &circles,
                  const std::set<std::pair<int, int>> &candidatePairs) {

    std::vector<std::pair<int, int>> collidingPairs;
    for (const auto &pair : candidatePairs) {
        const Circle &circleFirst{circles[pair.first]};
        const Circle &circleSecond{circles[pair.second]};

        if (circlesOverlap(circleFirst, circleSecond)) {
            collidingPairs.push_back(pair);
        }
    }

    return collidingPairs;
}
std::set<int>
getCollidingCircleIDs(const std::vector<std::pair<int, int>> &collidingPairs) {
    std::set<int> collidingIDs;
    for (const auto &pair : collidingPairs) {
        collidingIDs.insert(pair.first);
        collidingIDs.insert(pair.second);
    }

    return collidingIDs;
}
bool boxesOverlap(const Box &boxA, const Box &boxB) {
    return (boxA.x <= boxB.x + boxB.width && boxA.y <= boxB.y + boxB.height &&
            boxA.x + boxA.width >= boxB.x && boxA.y + boxA.height >= boxB.y);
}

bool pointInBox(double x, double y, const Box &box) {
    return (x >= box.x && x <= box.x + box.width && y >= box.y &&
            y <= box.y + box.height);
}

bool circleBoxOverlap(const Circle &circle, const Box &box) {
    for (int angle = 0; angle < 360; angle += 15) {
        double dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        double dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        if (pointInBox(dotX, dotY, box)) {
            return true;
        }
    }
    return false;
}
bool pointInPolygon(const Vector2 &point, const Polygon &polygon) {
    int count = 0;
    Vector2 firstPoint;
    Vector2 secondPoint;
    float fraction;
    float crossX;

    for (size_t i = 0; i < polygon.points.size(); i++) {
        firstPoint = polygon.points[i];
        if (i != polygon.points.size() - 1) {
            secondPoint = polygon.points[i + 1];
        } else {
            secondPoint = polygon.points[0];
        }

        if ((point.y >= firstPoint.y && point.y <= secondPoint.y) ||
            (point.y <= firstPoint.y && point.y >= secondPoint.y)) {
            fraction =
                (point.y - firstPoint.y) / (secondPoint.y - firstPoint.y);
            crossX = firstPoint.x + (fraction * (secondPoint.x - firstPoint.x));
            if (crossX > point.x) {
                count++;
            }
        }
    }
    if (count % 2) {
        return true;
    }
    return false;
}

bool circlePolygonOverlap(const Circle &circle, const Polygon &polygon) {
    Vector2 points;
    for (int angle = 0; angle < 360; angle += 15) {
        float dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        float dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        points = {dotX, dotY};
        if (pointInPolygon(points, polygon)) {
            return true;
        }
    }
    return false;
}
std::vector<std::pair<int, int>>
getBruteForceCollidingPairs(const std::vector<Circle> &circles) {
    std::vector<std::pair<int, int>> bruteForceCollidingPairs;
    for (size_t i = 0; i < circles.size(); i++) {
        for (size_t j = i + 1; j < circles.size(); j++) {
            if (circlesOverlap(circles[i], circles[j])) {
                const int firstID{static_cast<int>(i)};
                const int secondID{static_cast<int>(j)};

                bruteForceCollidingPairs.push_back({firstID, secondID});
            }
        }
    }
    return bruteForceCollidingPairs;
}
