#include "Collision.hpp"
#include "Shapes.hpp"
#include "SpatialGrid.hpp"
#include <gtest/gtest.h>
#include <set>
#include <utility>
#include <vector>

TEST(CircleOverlapTest, OverlappingCirclesReturnTrue) {
    // Arrange: prepare the data
    Circle firstCircle{100, 100, 50};
    Circle secondCircle{150, 100, 50};
    // Act: call the function
    bool result = circlesOverlap(firstCircle, secondCircle);
    // Assert: must be true
    EXPECT_TRUE(result);
}

TEST(CircleOverlapTest, SeparatedCirclesReturnFalse) {
    // Arrange: prepare the data
    Circle firstCircle{100, 100, 50};
    Circle secondCircle{300, 100, 50};
    // Act: call the function
    bool result = circlesOverlap(firstCircle, secondCircle);
    // Assert: must be true
    EXPECT_FALSE(result);
}

TEST(CircleOverlapTest, TouchingCirclesReturnTrue) {
    // Arrange: prepare the data
    Circle firstCircle{100, 100, 50};
    Circle secondCircle{200, 100, 50};
    // Act: call the function
    bool result = circlesOverlap(firstCircle, secondCircle);
    // Assert: must be true
    EXPECT_TRUE(result);
}

TEST(PointInBox, PointInsideReturnsTrue) {
    Box firstBox{100, 100, 200, 100};
    Vector2 pointInside{200, 150};

    bool result = pointInBox(pointInside.x, pointInside.y, firstBox);
    EXPECT_TRUE(result);
}

TEST(PointInBox, PointOutsideReturnsFalse) {
    Box firstBox{100, 100, 200, 100};
    Vector2 pointOutside{250, 250};

    bool result = pointInBox(pointOutside.x, pointOutside.y, firstBox);
    EXPECT_FALSE(result);
}

TEST(PointInBox, PointOnEdgeReturnsTrue) {
    Box firstBox{100, 100, 200, 100};
    Vector2 pointOnEdge{300, 150};

    bool result = pointInBox(pointOnEdge.x, pointOnEdge.y, firstBox);
    EXPECT_TRUE(result);
}

TEST(SpatialGridTest, GridPairsMatchBruteForcePairs) {
    std::vector<Circle> circles{
        {150, 150, 30},
        {180, 150, 30},
        {390, 150, 20},
        {420, 150, 20},
        {650, 30, 30}
    };
    SpatialGrid spatialGrid = SpatialGrid::initializeSpatialGrid();

    spatialGrid.rebuildGrid(circles);

    std::set<std::pair<int, int> > candidatePairs =
            spatialGrid.getAllCandidatePairs();

    std::vector<std::pair<int, int> > collidingPairs =
            getCollidingPairs(circles, candidatePairs);

    std::vector<std::pair<int, int> > bruteForceCollidingPairs =
            getBruteForceCollidingPairs(circles);

    EXPECT_EQ(bruteForceCollidingPairs.size(), 2);
    EXPECT_EQ(collidingPairs, bruteForceCollidingPairs);
}

TEST(pointInPolygon, IsInsideAtCornerHeight) {
    const Polygon diamond{{{100, 0}, {200, 100}, {100, 200}, {0, 100}}};
    Vector2 pointsInPolygon{100, 100};
    bool result = pointInPolygon(pointsInPolygon, diamond);
    EXPECT_TRUE(result);
}
