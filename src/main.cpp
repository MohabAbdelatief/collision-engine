#include <raylib.h>

int main() {
    InitWindow(800, 600, "Collision Engine");
    SetTargetFPS(60);
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
