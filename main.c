#include <math.h>
#include <stdio.h>
#include <raylib.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

#define INITIAL_WIDTH  300
#define INITIAL_HEIGHT 300
#define INITIAL_TILE_VALUE 2
#define INITIAL_TILE_COUNT 1

#define GRID_SIZE 3

typedef struct {
    size_t id;
    size_t value;
    Color color;
} Tile;

typedef struct {
    Tile *items;
    size_t count;
    size_t capacity;
} Tiles;

Tiles tiles = {0};

// [
//   X, X, X,
//   X, X, X,
//   X, X, X,
// ]
//
// 0 -> [0, 0] -> x: 0, y: 0
// 1 -> [0, 1]
// 2 -> [0, 2]
// 3 -> [1, 0]
// 4 -> [1, 1]
// 5 -> [1, 2]
// 6 -> [2, 0]
// 7 -> [2, 1]
// 8 -> [2, 2]

Tile create_tile()
{
    static size_t id_counter = 0;

    Tile t;

    t.id = ++id_counter;
    t.value = INITIAL_TILE_VALUE;
    t.color = BLACK;

    return t;
}

void log_tile_info()
{
    nob_log(INFO, "Tiles info: count=%zu", tiles.count);
    da_foreach(Tile, t, &tiles) {
        size_t index = t - tiles.items;
        nob_log(INFO, "{%zu}: id=%zu, value=%zu", index, t->id, t->value);
    }
}

int row_from_index(int index)
{
    return (index / GRID_SIZE);
}

int col_from_index(int index)
{
    return (index % GRID_SIZE);
}

void draw_text_center(Vector2 boundary, const char *text)
{
    float font_size = 32;
    float spacing = 1;

    Vector2 text_dim = MeasureTextEx(GetFontDefault(), text, font_size, spacing);

    int x = (boundary.x - text_dim.x) / 2;
    int y = (boundary.y - text_dim.y) / 2;

    DrawText(text, x, y, font_size, WHITE);
}

void draw_tile(Tile t, int w, int h, size_t row, size_t col)
{
    // TODO: Make the grid perfect square by removing some padding to `w` if needed
    int tile_width = w / GRID_SIZE;
    size_t x = col*tile_width;
    size_t y = row*tile_width;
    // printf("Drawing w=%d, h=%d, row=%zu, col=%zu, x=%zu, y=%zu, tile_width=%d\n", w, h, row, col, x, y, tile_width);
 
    DrawRectangle(x, y, tile_width, tile_width, t.color);

    // TODO: Wasn't there a better way to construct a new struct?
    Vector2 b;
    b.x = x + tile_width + (tile_width * col);
    b.y = y + tile_width + (tile_width * row);
    draw_text_center(b, "2");
}

void draw_tiles(int w, int h)
{
    da_foreach(Tile, t, &tiles) {
        size_t index = t - tiles.items;
        size_t row = row_from_index(index);
        size_t col = col_from_index(index);

        draw_tile(*t, w, h, row, col);
    }
}

int main(void)
{
    int w = INITIAL_WIDTH;
    int h = INITIAL_HEIGHT;

    for (int i = 0; i < INITIAL_TILE_COUNT; ++i) {
        da_append(&tiles, create_tile());
    }

    log_tile_info();

    // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(w, h, "2048");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        w = GetScreenWidth();
        h = GetScreenHeight();

        BeginDrawing();
        ClearBackground(DARKGRAY);
        draw_tiles(w, h);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
