#include "game.h"
#include "input.h"
#include "combat.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static void next_floor(GameState *game) {
int sx = 0, sy = 0;
map_generate(&game->map, game->floor_level, &sx, &sy);
game->player.x = sx;
game->player.y = sy;
entity_spawn_enemies(game->enemies, MAX_ENEMIES, &game->map, game->floor_level, sx, sy);
map_update_fov(&game->map, sx, sy, 8);
snprintf(game->status_msg, MAX_LOG_MSG, "Exploring Floor %d! [WASD] Move [E] Stairs", game->floor_level);
}
bool game_init(GameState *game) {
srand((unsigned int)time(NULL));
if (!renderer_init(&game->renderer)) return false;
game->running = true;
game_reset(game);
return true;
}
void game_reset(GameState *game) {
game->game_over = false;
game->floor_level = 1;
game->player_xp = 0;
game->player_level = 1;
entity_init_player(&game->player, 0, 0);
next_floor(game);
}
static void check_level_up(GameState *game) {
int req = game->player_level * 30;
if (game->player_xp >= req) {
game->player_xp -= req;
game->player_level++;
game->player.max_hp += 8;
game->player.hp = game->player.max_hp;
game->player.atk += 2;
snprintf(game->status_msg, MAX_LOG_MSG, "LEVEL UP! Reached Level %d (HP restored!)", game->player_level);
}
}
void game_run(GameState *game) {
while (game->running) {
InputCommand cmd = input_poll();
if (cmd == CMD_QUIT) {
game->running = false;
break;
}
if (cmd == CMD_RESTART) {
game_reset(game);
continue;
}
if (!game->game_over && cmd != CMD_NONE) {
bool turn_spent = false;
int nx = game->player.x;
int ny = game->player.y;
if (cmd == CMD_MOVE_UP)         { ny--; turn_spent = true; }
else if (cmd == CMD_MOVE_DOWN)  { ny++; turn_spent = true; }
else if (cmd == CMD_MOVE_LEFT)  { nx--; turn_spent = true; }
else if (cmd == CMD_MOVE_RIGHT) { nx++; turn_spent = true; }
else if (cmd == CMD_WAIT) {
if (game->player.hp < game->player.max_hp) game->player.hp++;
snprintf(game->status_msg, MAX_LOG_MSG, "You waited a turn (+1 HP).");
turn_spent = true;
} else if (cmd == CMD_DESCEND) {
if (game->map.tiles[game->player.y][game->player.x] == TILE_STAIRS) {
game->floor_level++;
next_floor(game);
} else {
snprintf(game->status_msg, MAX_LOG_MSG, "No stairs here to descend!");
}
}
if (turn_spent && (nx != game->player.x || ny != game->player.y)) {
int e_idx = entity_at(game->enemies, MAX_ENEMIES, nx, ny);
if (e_idx != -1) {
Entity *target = &game->enemies[e_idx];
int xp = target->xp_reward;
combat_attack(&game->player, target, &game->player, game->status_msg);
if (!target->active) {
game->player_xp += xp;
check_level_up(game);
}
} else if (map_is_walkable(&game->map, nx, ny)) {
game->player.x = nx;
game->player.y = ny;
if (game->map.tiles[ny][nx] == TILE_STAIRS) {
snprintf(game->status_msg, MAX_LOG_MSG, "Found stairs! Press [E] to descend.");
}
}
}
if (turn_spent) {
entity_update_ai(game->enemies, MAX_ENEMIES, &game->player, &game->map, game->status_msg);
map_update_fov(&game->map, game->player.x, game->player.y, 8);
if (!game->player.active) {
game->game_over = true;
snprintf(game->status_msg, MAX_LOG_MSG, "YOU DIED on Floor %d! Press [R] to restart.", game->floor_level);
}
}
}
renderer_render(&game->renderer, &game->map, &game->player, game->enemies,
MAX_ENEMIES, game->floor_level, game->player_xp,
game->player_level, game->status_msg, game->game_over);
SDL_Delay(1000 / TARGET_FPS);
}
}
void game_cleanup(GameState *game) {
renderer_cleanup(&game->renderer);
}
