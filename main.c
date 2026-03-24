#include <math.h>
#include <stdio.h>
#include <raylib.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

#define INITIAL_WIDTH  300
#define INITIAL_HEIGHT 300
#define INITIAL_TILE_VALUE 2
#define INITIAL_TILE_COUNT 2

#define GRID_SIZE 3

typedef struct {
    size_t row;
    size_t col;
} Position;

Position step_position(Position pos, int n)
{
    if (n <= 0) return pos;

    size_t new_col = pos.col + 1;
    size_t new_row = pos.row;
    if (new_col >= GRID_SIZE) {
        new_col = 0;
        new_row += 1;
    }
    if (new_row >= GRID_SIZE) {
        new_row = 0;
        new_col = 0;
    }

    Position new_pos = (Position) {
        .row = new_row,
        .col = new_col,
    };

    return step_position(new_pos, n - 1);
}

typedef struct {
    size_t id;
    size_t value;
    Position pos;
    Color color;
} Tile;

typedef struct {
    Tile *items;
    size_t count;
    size_t capacity;
} Tiles;

Tiles tiles = {0};

Tile create_tile(Position pos)
{
    static size_t id_counter = 0;

    Tile t;

    t.id = ++id_counter;
    t.value = INITIAL_TILE_VALUE;
    t.color = BLACK;
    t.pos = pos;

    return t;
}

void log_tile_info()
{
    nob_log(INFO, "Tiles info: count=%zu", tiles.count);
    da_foreach(Tile, t, &tiles) {
        size_t index = t - tiles.items;
        nob_log(INFO, "{%zu}: id=%zu, value=%zu, pos.row=%zu, pos.col=%zu", index, t->id, t->value, t->pos.row, t->pos.col);
    }
}

void draw_text_center(const char *text, Vector2 anchor)
{
    float font_size = 32;
    float spacing = 1;

    Vector2 text_dim = MeasureTextEx(GetFontDefault(), text, font_size, spacing);

    int x = (anchor.x - text_dim.x) / 2;
    int y = (anchor.y - text_dim.y) / 2;

    DrawText(text, x, y, font_size, WHITE);
}

void draw_tile(Tile t, int tile_width)
{
    size_t x = t.pos.col*tile_width;
    size_t y = t.pos.row*tile_width;
    // printf("Drawing row=%zu, col=%zu, x=%zu, y=%zu, tile_width=%d\n", t.pos.row, t.pos.col, x, y, tile_width);
 
    DrawRectangle(x, y, tile_width, tile_width, t.color);

    char text[8];
    snprintf(text, sizeof(text), "%zu", t.value);

    draw_text_center(text, (Vector2) {
        .x = x + tile_width + (tile_width * t.pos.col),
        .y = y + tile_width + (tile_width * t.pos.row),
    });
}

void draw_tiles(int w, int h)
{
    UNUSED(h);
    // TODO: Make the grid perfect square by removing some padding to `w` if needed
    int tile_width = w / GRID_SIZE;

    da_foreach(Tile, t, &tiles) {
        draw_tile(*t, tile_width);
    }
}

int main(void)
{
    int w = INITIAL_WIDTH;
    int h = INITIAL_HEIGHT;

    InitWindow(w, h, "2048");

    for (int i = 0; i < INITIAL_TILE_COUNT; ++i) {
        // TODO: Tiles can be placed on the same position
        Position pos = (Position) {
            .row = GetRandomValue(0, GRID_SIZE - 1),
            .col = GetRandomValue(0, GRID_SIZE - 1),
        };
        da_append(&tiles, create_tile(pos));
    }

    log_tile_info();

    // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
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
