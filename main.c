#include <math.h>
#include <stdio.h>
#include <raylib.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

#define INITIAL_TILE_VALUE 2
#define INITIAL_TILE_COUNT 2
#define MAX_VALUE 2048

#define GRID_SIZE 4
#define INITIAL_WIDTH  400
#define INITIAL_HEIGHT 400

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_RIGHT,
    DIR_LEFT,
} Direction;

// TODO: We can just store the value!
typedef struct {
    size_t id;
    size_t value;
    Color color;
} Tile;

Tile tiles[GRID_SIZE][GRID_SIZE] = {0};

void rotate_tiles()
{
    int rotatable_layers = GRID_SIZE / 2;

    for (int i = 0; i < rotatable_layers; ++i) {
        int first = i;
        int last = GRID_SIZE - 1 - i;

        for (int j = first; j < last; ++j) {
            int offset = j - first;

            Tile top_left = tiles[first][j];
            Tile top_right = tiles[j][last];
            Tile bot_right = tiles[last][last - offset];
            Tile bot_left = tiles[last - offset][first];

            tiles[first][j] = bot_left;
            tiles[j][last] = top_left;
            tiles[last][last - offset] = top_right;
            tiles[last - offset][first] = bot_right;
        }
    }
}

void update_tile_color(Tile *t) {
    float factor = log2(t->value) / log2(MAX_VALUE);
    t->color = Fade(RED, factor);
}

Tile create_tile()
{
    static size_t id_counter = 0;

    Tile t;

    t.id = ++id_counter;
    t.value = INITIAL_TILE_VALUE;
    update_tile_color(&t);

    return t;
}

void add_random_tile()
{
    typedef struct {
        Vector2 *items;
        size_t count;
        size_t capacity;
    } ET; // Empty tiles

    ET empty_tiles = {0};

    for (size_t row = 0; row < GRID_SIZE; ++row) {
        for (size_t col = 0; col < GRID_SIZE; ++col) {
            bool is_empty = tiles[row][col].id == 0;
            if (is_empty) da_append(&empty_tiles, ((Vector2) { .x = row, .y = col }));
        }
    }

    int random_idx = GetRandomValue(0, empty_tiles.count - 1);
    Vector2 random_vec = empty_tiles.items[random_idx];

    tiles[(int)random_vec.x][(int)random_vec.y] = create_tile();
}

void reset_tiles()
{
    memset(tiles, 0, sizeof(Tile) * GRID_SIZE * GRID_SIZE);

    for (int i = 0; i < INITIAL_TILE_COUNT; ++i) {
        add_random_tile();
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

void draw_tile(Tile t, int row, int col, int tile_width)
{
    size_t x = col*tile_width;
    size_t y = row*tile_width;
 
    DrawRectangle(x, y, tile_width, tile_width, t.color);

    char text[8];
    snprintf(text, sizeof(text), "%zu", t.value);

    draw_text_center(text, (Vector2) {
        .x = x + tile_width + (tile_width * col),
        .y = y + tile_width + (tile_width * row),
    });
}

void draw_tiles(int w, int h)
{
    UNUSED(h);
    // TODO: Make the grid perfect square by removing some padding to `w` if needed
    int tile_width = w / GRID_SIZE;

    for (size_t row = 0; row < GRID_SIZE; ++row) {
        for (size_t col = 0; col < GRID_SIZE; ++col) {
            Tile t = tiles[row][col];

            if (t.id != 0) {
                draw_tile(t, row, col, tile_width);
            }
        }
    }
}

// BUG:
// Scenario:
// 2, 2, 2, 2
// Expected:
// 0, 0, 4, 4
// Actual:
// 0, 4, 0, 4
bool move_tiles_up()
{
    bool moved_any = false;

    for (int row = GRID_SIZE - 1; row > 0; --row) {
        for (int col = 0; col < GRID_SIZE; ++col) {
            Tile *curr = &tiles[row][col];
            if (curr->id == 0) continue;

            Tile neighbor = tiles[row - 1][col];

            if (neighbor.id == 0) {
                tiles[row - 1][col] = *curr;
                curr->id = 0;
                moved_any = true;
            } else if (neighbor.value == curr->value) {
                curr->value = curr->value * 2;
                update_tile_color(curr);
                tiles[row - 1][col] = *curr;
                curr->id = 0;
                moved_any = true;
            }
        }
    }

    return moved_any;
}

bool move_tiles(Direction dir)
{
    bool moved_any = false;

    if (dir == DIR_UP) {
        moved_any |= move_tiles_up();
    }

    if (dir == DIR_DOWN) {
        rotate_tiles();
        rotate_tiles();
        moved_any |= move_tiles_up();
        rotate_tiles();
        rotate_tiles();
    }

    if (dir == DIR_RIGHT) {
        rotate_tiles();
        rotate_tiles();
        rotate_tiles();
        moved_any |= move_tiles_up();
        rotate_tiles();
    }

    if (dir == DIR_LEFT) {
        rotate_tiles();
        moved_any |= move_tiles_up();
        rotate_tiles();
        rotate_tiles();
        rotate_tiles();
    }

    return moved_any;
}

bool handle_keyboard_input()
{
    KeyboardKey k = GetKeyPressed();

    switch(k) {
        case KEY_UP:
        case KEY_W:
            return move_tiles(DIR_UP);
        case KEY_DOWN:
        case KEY_S:
            return move_tiles(DIR_DOWN);
        case KEY_RIGHT:
        case KEY_D:
            return move_tiles(DIR_RIGHT);
        case KEY_LEFT:
        case KEY_A:
            return move_tiles(DIR_LEFT);
        case KEY_R:
            reset_tiles();
            return false;
        default:
            return false;
    }
}

int count_empty_tiles()
{
    int count = 0;
    for (size_t row = 0; row < GRID_SIZE; ++row) {
        for (size_t col = 0; col < GRID_SIZE; ++col) {
            bool is_empty = tiles[row][col].id == 0;
            if (is_empty) count++;
        }
    }
    return count;
}

bool has_pair_up()
{
    for (int row = GRID_SIZE - 1; row > 0; --row) {
        for (int col = 0; col < GRID_SIZE; ++col) {
            if (tiles[row][col].value == tiles[row - 1][col].value) return true;
        }
    }
    return false;
}

bool is_game_over()
{
	bool ended = true;

	if (count_empty_tiles() > 0) {
		return false;
    }

	if (has_pair_up()) {
		return false;
    }

    rotate_tiles();
	if (has_pair_up()) {
		ended = false;
    }
    rotate_tiles();
    rotate_tiles();
    rotate_tiles();

	return ended;
}

void draw_game_over(int w, int h)
{
    char *text = "GAME OVER!";

    DrawRectangle(0, 0, w, h, RED);

    draw_text_center(text, (Vector2) {
        .x = w,
        .y = h,
    });

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        reset_tiles();
    }
}

int main(void)
{
    int w = INITIAL_WIDTH;
    int h = INITIAL_HEIGHT;

    InitWindow(w, h, "2048");

    reset_tiles();

    // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        w = GetScreenWidth();
        h = GetScreenHeight();

        BeginDrawing();
        ClearBackground(DARKGRAY);
        draw_tiles(w, h);

        if (is_game_over()) {
            draw_game_over(w, h);
        } else {
            bool moved_any = handle_keyboard_input();
            if (moved_any) {
                add_random_tile();
            }
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
