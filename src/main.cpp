#include <cmath>
#include <raylib.h>

struct Circle {
    int x, y, radius;
};
struct Box {
    int x, y, width, height;
};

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

int main() {
    const int speed = 4;
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    Box redBox{200, 350, 200, 100};
    Circle circleWhite{600, 450, 40};
    Circle circlePurple{425, 225, 25};

    while (!WindowShouldClose()) {
        Color boxColor;
        Color circleColor;
        if (IsKeyDown(KEY_LEFT)) {
            circleWhite.x -= speed;
            if (circleWhite.x - circleWhite.radius <= 0) {
                circleWhite.x = 0 + circleWhite.radius;
            }
        }
        if (IsKeyDown(KEY_RIGHT)) {
            circleWhite.x += speed;
            if (circleWhite.x + circleWhite.radius >= screenWidth) {
                circleWhite.x = screenWidth - circleWhite.radius;
            }
        }
        if (IsKeyDown(KEY_UP)) {
            circleWhite.y -= speed;
            if (circleWhite.y - circleWhite.radius <= 0) {
                circleWhite.y = 0 + circleWhite.radius;
            }
        }
        if (IsKeyDown(KEY_DOWN)) {
            circleWhite.y += speed;
            if (circleWhite.y + circleWhite.radius >= screenHeight) {
                circleWhite.y = screenHeight - circleWhite.radius;
            }
        }

        Box circleBox{circleWhite.x - circleWhite.radius,
                      circleWhite.y - circleWhite.radius,
                      2 * circleWhite.radius, 2 * circleWhite.radius};
        boxColor = boxesOverlap(redBox, circleBox) ? YELLOW : RED;
        circleColor =
            circlesOverlap(circleWhite, circlePurple) ? WHITE : PURPLE;

        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle(redBox.x, redBox.y, redBox.width, redBox.height,
                      boxColor);
        DrawCircle(circlePurple.x, circlePurple.y, circlePurple.radius,
                   circleColor);
        DrawCircle(circleWhite.x, circleWhite.y, circleWhite.radius,
                   circleColor);
        DrawRectangleLines(circleWhite.x - circleWhite.radius,
                           circleWhite.y - circleWhite.radius,
                           2 * circleWhite.radius, 2 * circleWhite.radius,
                           GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
