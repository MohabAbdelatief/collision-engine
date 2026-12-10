#include <algorithm>
#include <cmath>
#include <raylib.h>
#include <vector>

// MARK: - SHAPES
struct Circle {
    int x, y, radius;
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
//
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
// MARK: - Collision Detection
bool circlesOverlap(const Circle &circleA, const Circle &circleB) {
    // Pythagoras Theorem
    const int dx = circleB.x - circleA.x, dy = circleB.y - circleA.y;
    double distance = std::sqrt(std::pow(dx, 2) + std::pow(dy, 2));
    return (distance <= circleA.radius + circleB.radius);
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
// MARK: - DEMO
int main() {
    const int speed = 4;
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    Box redBox{200, 350, 200, 100};
    Circle circleBlack{600, 450, 40};
    Circle circlePurple{425, 225, 25};
    Polygon rock{{{500, 100}, {650, 90}, {700, 220}, {600, 320}, {480, 280}}};
    Polygon triangle{{{0, 100}, {50, 100}, {25, 50}}};
    Ray2D ray{{450, 200}, {screenWidth, 200}};
    Projection rockProjection;
    Vector2 rockNormalEdgeSide2 = getNormal(rock.points[1], rock.points[2]);

    while (!WindowShouldClose()) {
        Color boxColor;
        Color circleColor;
        Color rockColor;
        Color triangleColor;

        if (IsKeyDown(KEY_LEFT)) {
            circleBlack.x -= speed;
            if (circleBlack.x - circleBlack.radius <= 0) {
                circleBlack.x = 0 + circleBlack.radius;
            }
        }
        if (IsKeyDown(KEY_RIGHT)) {
            circleBlack.x += speed;
            if (circleBlack.x + circleBlack.radius >= screenWidth) {
                circleBlack.x = screenWidth - circleBlack.radius;
            }
        }
        if (IsKeyDown(KEY_UP)) {
            circleBlack.y -= speed;
            if (circleBlack.y - circleBlack.radius <= 0) {
                circleBlack.y = 0 + circleBlack.radius;
            }
        }
        if (IsKeyDown(KEY_DOWN)) {
            circleBlack.y += speed;
            if (circleBlack.y + circleBlack.radius >= screenHeight) {
                circleBlack.y = screenHeight - circleBlack.radius;
            }
        }

        boxColor = circleBoxOverlap(circleBlack, redBox) ? YELLOW : RED;
        circleColor =
            circlesOverlap(circleBlack, circlePurple) ? BLACK : PURPLE;
        rockColor = circlePolygonOverlap(circleBlack, rock) ? PURPLE : BLACK;
        triangleColor = PURPLE;
        
        rockProjection = projectPolygon(rock, rockNormalEdgeSide2);
        
        BeginDrawing();
        ClearBackground(WHITE);
        DrawRectangle(redBox.x, redBox.y, redBox.width, redBox.height,
                      boxColor);
        DrawCircle(circlePurple.x, circlePurple.y, circlePurple.radius,
                   circleColor);
        DrawCircle(circleBlack.x, circleBlack.y, circleBlack.radius,
                   circleColor);
        DrawCircleV(ray.start, 4, RED);
        DrawLineV(ray.start, ray.end, RED);
        DrawLine(rock.points[1].x, rock.points[1].y,
                 rock.points[1].x + rockNormalEdgeSide2.x,
                 rock.points[1].y + rockNormalEdgeSide2.y, GREEN);
        DrawText(TextFormat("Minimum: %.0f", rockProjection.min), 10, 10, 20, BLACK);
        DrawText(TextFormat("Maximum: %.0f", rockProjection.max), 10, 30, 20, BLACK);
        
        for (size_t i = 0; i < rock.points.size(); i++) {
            if (i != rock.points.size() - 1) {
                DrawLineV(rock.points[i], rock.points[i + 1], rockColor);
            } else {
                DrawLineV(rock.points[i], rock.points[0], rockColor);
            }
        }

        for (size_t i = 0; i < triangle.points.size(); i++) {
            if (i != triangle.points.size() - 1) {
                DrawLineV(triangle.points[i], triangle.points[i + 1],
                          triangleColor);
            } else {
                DrawLineV(triangle.points[i], triangle.points[0],
                          triangleColor);
            }
        }

        for (int angle = 0; angle < 360; angle += 15) {
            double dotX =
                circleBlack.x + circleBlack.radius * std::cos(angle * DEG2RAD);
            double dotY =
                circleBlack.y + circleBlack.radius * std::sin(angle * DEG2RAD);
            Color dotColor = pointInBox(dotX, dotY, redBox) ? BLUE : ORANGE;
            DrawCircle(dotX, dotY, 4, dotColor);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
