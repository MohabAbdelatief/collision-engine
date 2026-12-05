#include <raylib.h>

struct Box {
    int x, y, width, height;
};
bool boxesOverlap(const Box &boxA, const Box &boxB) {
    return (boxA.x <= boxB.x + boxB.width && boxA.y <= boxB.y + boxB.height &&
            boxA.x + boxA.width >= boxB.x && boxA.y + boxA.height >= boxB.y);
}
int main() {
    int centreX = 425, centreY = 225, radius = 25;
    int rWidth = 200, rHeight = 100, rXpos = 200, rYpos = 350;
    const int speed = 4;
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        Box circleBox{centreX - radius, centreY - radius, 2 * radius,
                      2 * radius};
        Box redBox{rXpos, rYpos, rWidth, rHeight};
        Color boxColor;
        if (IsKeyDown(KEY_LEFT)) {
            centreX -= speed;
            if (centreX - radius <= 0) {
                centreX = 0 + radius;
            }
        }
        if (IsKeyDown(KEY_RIGHT)) {
            centreX += speed;
            if (centreX + radius >= screenWidth) {
                centreX = screenWidth - radius;
            }
        }
        if (IsKeyDown(KEY_UP)) {
            centreY -= speed;
            if (centreY - radius <= 0) {
                centreY = 0 + radius;
            }
        }
        if (IsKeyDown(KEY_DOWN)) {
            centreY += speed;
            if (centreY + radius >= screenHeight) {
                centreY = screenHeight - radius;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        boxColor = boxesOverlap(redBox, circleBox) ? YELLOW : RED;
        DrawRectangle(rXpos, rYpos, rWidth, rHeight, boxColor);
        DrawCircle(centreX, centreY, radius, WHITE);
        DrawRectangleLines(centreX - radius, centreY - radius, 2 * radius,
                           2 * radius, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
