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
// Total tiles count
#define TTC GRID_SIZE*GRID_SIZE

typedef struct {
    size_t row;
    size_t col;
} Position;

// BUGS:
// spamming in one direction shouldn't work
// the order of merging should be reversed Example:
//     2, 2, 2 with action RIGHT should be: 4, 2, 0 but it is: 2, 4, 0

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
    Color color;
} Tile;

Tile tiles[TTC] = {0};

int row_from_index(int index)
{
    return (index / GRID_SIZE);
}

int col_from_index(int index)
{
    return (index % GRID_SIZE);
}

Position pos_from_index(int index)
{
    return (Position) {
        .row = row_from_index(index),
        .col = col_from_index(index),
    };
}

int index_from_pos(Position pos) {
    return (pos.row * GRID_SIZE) + pos.col;

    // int index = 0;
    //
    // size_t row = pos.row;
    // size_t col = pos.col;
    //
    // // r * GRID_SIZE + col
    // // 1
    //
    // while(row > 0 && col > 0) {
    //     if (--col < 0) {
    //         col = GRID_SIZE;
    //         row--;
    //     }
    //
    //     index++;
    // }
    //
    // return index;
}

Tile create_tile()
{
    static size_t id_counter = 0;

    Tile t;

    t.id = ++id_counter;
    t.value = INITIAL_TILE_VALUE;
    t.color = BLACK;

    return t;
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

void draw_tile(Tile t, Position pos, int tile_width)
{
    size_t x = pos.col*tile_width;
    size_t y = pos.row*tile_width;
    // printf("Drawing row=%zu, col=%zu, x=%zu, y=%zu, tile_width=%d\n", t.pos.row, t.pos.col, x, y, tile_width);
 
    DrawRectangle(x, y, tile_width, tile_width, t.color);

    char text[8];
    snprintf(text, sizeof(text), "%zu", t.value);

    draw_text_center(text, (Vector2) {
        .x = x + tile_width + (tile_width * pos.col),
        .y = y + tile_width + (tile_width * pos.row),
    });
}

void draw_tiles(int w, int h)
{
    UNUSED(h);
    // TODO: Make the grid perfect square by removing some padding to `w` if needed
    int tile_width = w / GRID_SIZE;

    for (size_t i = 0; i < ARRAY_LEN(tiles); ++i) {
        Tile t = tiles[i];

        // TODO: I don't think this is a good idea for checking if tile is there or not
        if (t.id != 0) {
            Position pos = pos_from_index(i);
            draw_tile(t, pos, tile_width);
        }
    }
}

void move_or_merge_tiles(int index, int neighbor_index)
{
    Tile *current = &tiles[index];
    if (current->id == 0) return;

    Tile neighbor = tiles[neighbor_index];

    if (neighbor.id == 0) {
        // Move tiles
        tiles[neighbor_index] = *current;
        current->id = 0;
    } else if (neighbor.value == current->value) {
        // Merge tiles
        current->value = current->value * 2;
        tiles[neighbor_index] = *current;
        current->id = 0;
    }
}

void add_random_tile()
{
    typedef struct {
        int *items;
        size_t count;
        size_t capacity;
    } ET;

    ET empty_tiles = {0};

    for (int i = 0; i < TTC; ++i) {
        bool is_empty = tiles[i].id == 0;
        if (is_empty) da_append(&empty_tiles, i);
    }

    size_t random_index = empty_tiles.items[GetRandomValue(0, empty_tiles.count - 1)];

    tiles[random_index] = create_tile();
}

// TODO: Rename this
void do_action()
{
    if (IsKeyPressed(KEY_DOWN)) {
        for (int row = 0; row < GRID_SIZE - 1; ++row) {
            for (int col = 0; col < GRID_SIZE; ++col) {
                int index = index_from_pos((Position) {
                    .row = row,
                    .col = col,
                });
                int neighbor_index = index + GRID_SIZE;

                move_or_merge_tiles(index, neighbor_index);
            }
        }
        add_random_tile();
    }

    if (IsKeyPressed(KEY_UP)) {
        for (int row = GRID_SIZE - 1; row > 0; --row) {
            for (int col = 0; col < GRID_SIZE; ++col) {
                int index = index_from_pos((Position) {
                    .row = row,
                    .col = col,
                });
                int neighbor_index = index - GRID_SIZE;

                move_or_merge_tiles(index, neighbor_index);
            }
        }
        add_random_tile();
    }

    if (IsKeyPressed(KEY_RIGHT)) {
        for (int col = 0; col < GRID_SIZE - 1; ++col) {
            for (int row = 0; row < GRID_SIZE; ++row) {
                int index = index_from_pos((Position) {
                    .row = row,
                    .col = col,
                });                
                int neighbor_index = index + 1;

                move_or_merge_tiles(index, neighbor_index);
            }
        }
        add_random_tile();
    }

    if (IsKeyPressed(KEY_LEFT)) {
        for (int col = GRID_SIZE - 1; col > 0; --col) {
            for (int row = 0; row < GRID_SIZE; ++row) {
                int index = index_from_pos((Position) {
                    .row = row,
                    .col = col,
                });                
                int neighbor_index = index - 1;

                move_or_merge_tiles(index, neighbor_index);
            }
        }
        add_random_tile();
    }
}

int main(void)
{
    int w = INITIAL_WIDTH;
    int h = INITIAL_HEIGHT;

    InitWindow(w, h, "2048");

    for (int i = 0; i < INITIAL_TILE_COUNT; ++i) {
        add_random_tile();
    }

    // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        w = GetScreenWidth();
        h = GetScreenHeight();

        BeginDrawing();
        ClearBackground(DARKGRAY);
        draw_tiles(w, h);

        do_action();

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
