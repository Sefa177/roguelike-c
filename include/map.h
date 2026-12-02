#ifndef MAP_H
#define MAP_H

#include <stdbool.h>
#include "config.h"

typedef enum {
    TILE_VOID = 0,
    TILE_WALL,
    TILE_FLOOR,
    TILE_STAIRS
} TileType;

typedef struct {
    int x, y, w, h;
} Room;

typedef struct {
    TileType tiles[MAP_HEIGHT][MAP_WIDTH];
    bool explored[MAP_HEIGHT][MAP_WIDTH];
    bool visible[MAP_HEIGHT][MAP_WIDTH];
    Room rooms[MAX_ROOMS];
    int room_count;
    int stairs_x, stairs_y;
} DungeonMap;

void map_generate(DungeonMap *map, int floor_level, int *spawn_x, int *spawn_y);
bool map_is_walkable(const DungeonMap *map, int x, int y);
void map_update_fov(DungeonMap *map, int px, int py, int radius);

#endif
