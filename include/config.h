#ifndef CONFIG_H
#define CONFIG_H

#define GAME_TITLE      "Roguelike-C | Modular C11 Dungeon Engine"
#define TILE_SIZE       24
#define MAP_WIDTH       40
#define MAP_HEIGHT      26
#define HUD_HEIGHT      64

#define SCREEN_WIDTH    (MAP_WIDTH * TILE_SIZE)
#define SCREEN_HEIGHT   (MAP_HEIGHT * TILE_SIZE + HUD_HEIGHT)
#define TARGET_FPS      60

#define MAX_ROOMS       14
#define MIN_ROOM_SIZE   4
#define MAX_ROOM_SIZE   9
#define MAX_ENEMIES     24
#define MAX_LOG_MSG     96

#endif
