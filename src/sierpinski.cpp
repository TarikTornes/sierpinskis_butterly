#include "sierpinski.hpp"

static Vector2 midpoint(Vector2 p, Vector2 q) {
    return {(p.x + q.x) / 2, (p.y + q.y) / 2};
}

void drawSierpinski(Vector2 top, Vector2 left, Vector2 right, int depth) {
    if (depth == 0) {
        DrawLineV(top, left, BLACK);
        DrawLineV(left, right, BLACK);
        DrawLineV(right, top, BLACK);
        return;
    }

    Vector2 topLeft = midpoint(top, left);
    Vector2 bottom = midpoint(left, right);
    Vector2 topRight = midpoint(right, top);

    drawSierpinski(top, topLeft, topRight, depth - 1);
    drawSierpinski(topLeft, left, bottom, depth - 1);
    drawSierpinski(topRight, bottom, right, depth - 1);
}
