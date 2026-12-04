#include <raylib.h>

#include "sierpinski.hpp"

int main() {
    InitWindow(800, 800, "Sierpinski Triangle");
    SetTargetFPS(60);

    Vector2 top = {400, 100};
    Vector2 left = {50, 706};
    Vector2 right = {750, 706};
    int depth = 5;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_UP) && depth < 15) depth++;
        if (IsKeyPressed(KEY_DOWN) && depth > 0) depth--;

        BeginDrawing();
        ClearBackground(RAYWHITE);
        drawSierpinski(top, left, right, depth);
        DrawText(TextFormat("Depth: %d   (UP / DOWN)", depth), 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
