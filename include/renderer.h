#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include "map.h"
#include "entity.h"

typedef struct {
    SDL_Window *window;
    SDL_Renderer *sdl_ren;
    SDL_Texture *tex_player;
    SDL_Texture *tex_tileset;
    SDL_Texture *tex_enemies;
} Renderer;

bool renderer_init(Renderer *ren);
void renderer_render(Renderer *ren, const DungeonMap *map, const Entity *player,
                     const Entity enemies[], int max_enemies, int floor_level,
                     int xp, int level, const char *log_msg, bool game_over);
void renderer_cleanup(Renderer *ren);

#endif
