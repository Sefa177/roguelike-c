#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "config.h"
#include "map.h"
#include "entity.h"
#include "renderer.h"

typedef struct {
    bool running;
    bool game_over;
    int floor_level;
    int player_xp;
    int player_level;
    DungeonMap map;
    Entity player;
    Entity enemies[MAX_ENEMIES];
    char status_msg[MAX_LOG_MSG];
    Renderer renderer;
} GameState;

bool game_init(GameState *game);
void game_reset(GameState *game);
void game_run(GameState *game);
void game_cleanup(GameState *game);

#endif
