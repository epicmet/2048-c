#include <stdio.h>
#include <raylib.h>

#define INITIAL_WIDTH  800;
#define INITIAL_HEIGHT 600;

int main(void)
{
    int w = INITIAL_WIDTH;
    int h = INITIAL_HEIGHT;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "2048");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        w = GetScreenWidth();
        h = GetScreenHeight();

        BeginDrawing();
        ClearBackground(RED);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
