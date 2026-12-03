#include <raylib.h>

int main() {
    InitWindow(800, 600, "Collision Engine");
    SetTargetFPS(60);

    int centreX = 425, centreY = 225, radius = 25;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle(0, 0, 400, 200, RED);
        DrawCircle(centreX, centreY, radius, WHITE);
        DrawRectangleLines(centreX - radius, centreY - radius, 2 * radius, 2 * radius,
                           GREEN);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
