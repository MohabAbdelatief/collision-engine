#include <raylib.h>

int main() {
    int centreX = 425, centreY = 225, radius = 25;
    const int speed = 4;
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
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
        DrawRectangle(0, 0, 400, 200, RED);
        DrawCircle(centreX, centreY, radius, WHITE);
        DrawRectangleLines(centreX - radius, centreY - radius, 2 * radius,
                           2 * radius, GREEN);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
