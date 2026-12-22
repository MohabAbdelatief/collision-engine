#include "Collision.hpp"
#include "Shapes.hpp"
#include <gtest/gtest.h>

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
