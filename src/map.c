#include "map.h"
#include <stdlib.h>
#include <math.h>

static int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

static bool rooms_overlap(const Room *a, const Room *b) {
    return (a->x - 1 <= b->x + b->w) && (a->x + a->w + 1 >= b->x) &&
           (a->y - 1 <= b->y + b->h) && (a->y + a->h + 1 >= b->y);
}

static void carve_room(DungeonMap *map, const Room *r) {
    for (int y = r->y; y < r->y + r->h; y++) {
        for (int x = r->x; x < r->x + r->w; x++) {
            map->tiles[y][x] = TILE_FLOOR;
        }
    }
}

static void carve_corridor(DungeonMap *map, int x1, int y1, int x2, int y2) {
    int x = x1, y = y1;
    while (x != x2) {
        map->tiles[y][x] = TILE_FLOOR;
        x += (x2 > x) ? 1 : -1;
    }
    while (y != y2) {
        map->tiles[y][x] = TILE_FLOOR;
        y += (y2 > y) ? 1 : -1;
    }
}

void map_generate(DungeonMap *map, int floor_level, int *spawn_x, int *spawn_y) {
    (void)floor_level;
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->tiles[y][x] = TILE_VOID;
            map->explored[y][x] = false;
            map->visible[y][x] = false;
        }
    }

    map->room_count = 0;
    for (int attempt = 0; attempt < 80 && map->room_count < MAX_ROOMS; attempt++) {
        Room r;
        r.w = rand_range(MIN_ROOM_SIZE, MAX_ROOM_SIZE);
        r.h = rand_range(MIN_ROOM_SIZE, MAX_ROOM_SIZE);
        r.x = rand_range(2, MAP_WIDTH - r.w - 3);
        r.y = rand_range(2, MAP_HEIGHT - r.h - 3);

        bool overlap = false;
        for (int i = 0; i < map->room_count; i++) {
            if (rooms_overlap(&r, &map->rooms[i])) {
                overlap = true;
                break;
            }
        }
        if (!overlap) {
            carve_room(map, &r);
            if (map->room_count > 0) {
                Room prev = map->rooms[map->room_count - 1];
                carve_corridor(map, prev.x + prev.w / 2, prev.y + prev.h / 2,
                               r.x + r.w / 2, r.y + r.h / 2);
            }
            map->rooms[map->room_count++] = r;
        }
    }

    // Surround floor tiles with dungeon walls
    for (int y = 1; y < MAP_HEIGHT - 1; y++) {
        for (int x = 1; x < MAP_WIDTH - 1; x++) {
            if (map->tiles[y][x] == TILE_VOID) {
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        if (map->tiles[y + dy][x + dx] == TILE_FLOOR) {
                            map->tiles[y][x] = TILE_WALL;
                        }
                    }
                }
            }
        }
    }

    Room first = map->rooms[0];
    *spawn_x = first.x + first.w / 2;
    *spawn_y = first.y + first.h / 2;

    Room last = map->rooms[map->room_count - 1];
    map->stairs_x = last.x + last.w / 2;
    map->stairs_y = last.y + last.h / 2;
    map->tiles[map->stairs_y][map->stairs_x] = TILE_STAIRS;
}

bool map_is_walkable(const DungeonMap *map, int x, int y) {
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return false;
    TileType t = map->tiles[y][x];
    return (t == TILE_FLOOR || t == TILE_STAIRS);
}

void map_update_fov(DungeonMap *map, int px, int py, int radius) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->visible[y][x] = false;
        }
    }
for (int deg = 0; deg < 360; deg += 2) {
double rad = deg * 3.14159265 / 180.0;
double dx = cos(rad);
double dy = sin(rad);
double rx = px + 0.5;
double ry = py + 0.5;
for (int step = 0; step <= radius; step++) {
int tx = (int)rx;
int ty = (int)ry;
if (tx < 0 || tx >= MAP_WIDTH || ty < 0 || ty >= MAP_HEIGHT) break;
map->visible[ty][tx] = true;
map->explored[ty][tx] = true;
if (map->tiles[ty][tx] == TILE_WALL) break;
rx += dx;
ry += dy;
}
}
}
