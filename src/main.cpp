#include <raylib.h>

#include <array>
#include <thread>
#include <vector>

#include "butterfly.hpp"
#include "chaos.hpp"
#include "sierpinski.hpp"

enum class Screen { Menu, ThreadSelect, Recursive, Chaos, Butterfly };

int main() {
    InitWindow(800, 800, "Sierpinski Triangle");
    SetTargetFPS(60);

    Vector2 top = {400, 100};
    Vector2 left = {50, 706};
    Vector2 right = {750, 706};
    std::array<Vector2, 3> corners = {top, left, right};
    std::array<Color, 8> threadColors = {RED, BLUE, DARKGREEN, ORANGE, PURPLE, MAROON, SKYBLUE, BROWN};
    std::array<const char*, 3> menuItems = {"Recursive", "Chaos game", "Butterfly"};
    int cpuCores = static_cast<int>(std::thread::hardware_concurrency());

    Screen screen = Screen::Menu;
    int menuChoice = 0;
    int depth = 5;
    int threadCount = 4;
    int pointsShown = 0;
    std::vector<Chain> chains;
    int k = 5;
    int stageShown = 0;
    bool butterflyCorrect = false;
    std::vector<Grid> stages;
    int points_jumped = 1;

    while (!WindowShouldClose()) {
        bool upPressed = IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP);
        bool downPressed = IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN);
        bool rightPressed = IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT);
        bool leftPressed = IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT);

        if (screen == Screen::Menu) {
            if (upPressed && menuChoice > 0) menuChoice--;
            if (downPressed && menuChoice < 2) menuChoice++;
            if (IsKeyPressed(KEY_ENTER)) {
                screen = menuChoice == 0 ? Screen::Recursive : Screen::ThreadSelect;
            }
        } else if (screen == Screen::ThreadSelect) {
            if (upPressed && threadCount < 16) threadCount++;
            if (downPressed && threadCount > 1) threadCount--;
            if (IsKeyPressed(KEY_ENTER) && menuChoice == 1) {
                chains = makeChains(threadCount, top);
                pointsShown = 0;
                screen = Screen::Chaos;
            } else if (IsKeyPressed(KEY_ENTER) && menuChoice == 2) {
                stages = runButterfly(k, threadCount);
                butterflyCorrect = isSierpinski(stages.back(), 1 << k);
                stageShown = 0;
                screen = Screen::Butterfly;
            }
        } else if (screen == Screen::Recursive) {
            if (upPressed && depth < 15) depth++;
            if (downPressed && depth > 0) depth--;
        } else if (screen == Screen::Chaos) {
            if (rightPressed) {
                pointsShown += points_jumped;
                if (pointsShown > static_cast<int>(chains[0].points.size())) {
                    extendChains(chains, corners, points_jumped);
                }
            }
            if (leftPressed && pointsShown > 0) pointsShown -= points_jumped;
        } else if (screen == Screen::Butterfly) {
            if (rightPressed && stageShown < k) stageShown++;
            if (leftPressed && stageShown > 0) stageShown--;
            int newK = k;
            if (upPressed && k < 9) newK++;
            if (downPressed && k > 1) newK--;
            if (newK != k) {
                k = newK;
                stages = runButterfly(k, threadCount);
                butterflyCorrect = isSierpinski(stages.back(), 1 << k);
                stageShown = 0;
            }
        }

        if (screen != Screen::Menu && IsKeyPressed(KEY_BACKSPACE)) screen = Screen::Menu;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (screen == Screen::Menu) {
            DrawText("Sierpinski Triangle", 200, 250, 40, BLACK);
            for (int i = 0; i < 3; i++) {
                DrawText(TextFormat("%s %s", menuChoice == i ? ">" : " ", menuItems[i]), 280, 360 + i * 50, 30,
                         menuChoice == i ? RED : DARKGRAY);
            }
            DrawText("UP / DOWN to choose, ENTER to start", 210, 560, 20, GRAY);
        } else if (screen == Screen::ThreadSelect) {
            DrawText(menuItems[menuChoice], 300, 250, 40, BLACK);
            DrawText(TextFormat("Threads: %d", threadCount), 310, 360, 30, RED);
            DrawText(TextFormat("Your CPU has %d cores", cpuCores), 290, 410, 20, GRAY);
            DrawText("UP / DOWN to change, ENTER to start", 210, 520, 20, GRAY);
            DrawText("BACKSPACE: menu", 310, 550, 20, GRAY);
        } else if (screen == Screen::Recursive) {
            drawSierpinski(top, left, right, depth);
            DrawText(TextFormat("Depth: %d   (UP / DOWN)", depth), 10, 10, 20, DARKGRAY);
            DrawText("BACKSPACE: menu", 10, 35, 20, GRAY);
        } else if (screen == Screen::Chaos) {
            for (Vector2 corner : corners) {
                DrawCircleV(corner, 5, BLACK);
            }
            for (int t = 0; t < threadCount; t++) {
                Color color = threadColors[t % threadColors.size()];
                for (int i = 0; i < pointsShown; i++) {
                    DrawRectangleV({chains[t].points[i].x - 1, chains[t].points[i].y - 1}, {2, 2}, color);
                }
                if (pointsShown > 0) {
                    DrawCircleV(chains[t].points[pointsShown - 1], 5, color);
                }
            }
            DrawText(TextFormat("Threads: %d   Points per thread: %d   Total: %d", threadCount, pointsShown,
                                threadCount * pointsShown),
                     10, 10, 20, DARKGRAY);
            DrawText("RIGHT: +1 per thread   LEFT: -1   BACKSPACE: menu", 10, 35, 20, GRAY);
        } else if (screen == Screen::Butterfly) {
            int n = 1 << k;
            int cell = 680 / n;
            int bit = stageShown - 1;
            const Grid& grid = stages[stageShown];
            for (int row = 0; row < n; row++) {
                Color color = BLACK;
                if (stageShown > 0 && (row & (1 << bit))) {
                    color = threadColors[threadOfPair(pairOfRow(row, bit), n / 2, threadCount) % threadColors.size()];
                }
                for (int col = 0; col < n; col++) {
                    if (grid[row * n + col]) {
                        DrawRectangle(60 + col * cell, 90 + row * cell, cell, cell, color);
                    }
                }
            }
            DrawText(TextFormat("Stage: %d / %d   Grid: %d x %d   Threads: %d", stageShown, k, n, n, threadCount), 10,
                     10, 20, DARKGRAY);
            DrawText("RIGHT / LEFT: stage   UP / DOWN: grid size   BACKSPACE: menu", 10, 35, 20, GRAY);
            if (stageShown == k) {
                DrawText(butterflyCorrect ? "Check (row & col) == col: OK" : "Check (row & col) == col: FAILED", 10, 60,
                         20, butterflyCorrect ? DARKGREEN : RED);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
