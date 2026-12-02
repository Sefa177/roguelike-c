#include "renderer.h"
#include <SDL2/SDL_image.h>
#include <stdio.h>
static SDL_Texture *try_load_tex(SDL_Renderer *ren, const char *path) {
SDL_Surface *surf = IMG_Load(path);
if (!surf) return NULL;
SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);
SDL_FreeSurface(surf);
return tex;
}
bool renderer_init(Renderer *ren) {
if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) return false;
IMG_Init(IMG_INIT_PNG);
ren->window = SDL_CreateWindow(GAME_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
if (!ren->window) return false;
ren->sdl_ren = SDL_CreateRenderer(ren->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
if (!ren->sdl_ren) return false;
// Optional sprite loading (falls back cleanly to procedural pixel rendering)
ren->tex_player  = try_load_tex(ren->sdl_ren, "assets/sprites/player.png");
ren->tex_tileset = try_load_tex(ren->sdl_ren, "assets/sprites/tileset.png");
ren->tex_enemies = try_load_tex(ren->sdl_ren, "assets/sprites/enemies.png");
return true;
}
static void draw_bar(SDL_Renderer *r, int x, int y, int w, int h, float ratio, SDL_Color fg) {
SDL_Rect bg_r = {x, y, w, h};
SDL_SetRenderDrawColor(r, 40, 44, 52, 255);
SDL_RenderFillRect(r, &bg_r);
if (ratio < 0.0f) ratio = 0.0f;
if (ratio > 1.0f) ratio = 1.0f;
SDL_Rect fg_r = {x + 2, y + 2, (int)((w - 4) * ratio), h - 4};
SDL_SetRenderDrawColor(r, fg.r, fg.g, fg.b, 255);
SDL_RenderFillRect(r, &fg_r);
}
void renderer_render(Renderer *ren, const DungeonMap *map, const Entity *player,
const Entity enemies[], int max_enemies, int floor_level,
int xp, int level, const char *log_msg, bool game_over) {
SDL_Renderer *r = ren->sdl_ren;
SDL_SetRenderDrawColor(r, 12, 14, 20, 255);
SDL_RenderClear(r);
// 1. Dungeon Tiles
for (int y = 0; y < MAP_HEIGHT; y++) {
for (int x = 0; x < MAP_WIDTH; x++) {
if (!map->explored[y][x]) continue;
bool vis = map->visible[y][x];
SDL_Rect dst = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
TileType t = map->tiles[y][x];
if (t == TILE_WALL) {
SDL_SetRenderDrawColor(r, vis ? 95 : 42, vis ? 102 : 46, vis ? 120 : 56, 255);
SDL_RenderFillRect(r, &dst);
SDL_SetRenderDrawColor(r, 25, 28, 36, 255);
SDL_RenderDrawRect(r, &dst);
} else if (t == TILE_FLOOR) {
SDL_SetRenderDrawColor(r, vis ? 36 : 18, vis ? 40 : 20, vis ? 52 : 26, 255);
SDL_RenderFillRect(r, &dst);
} else if (t == TILE_STAIRS) {
SDL_SetRenderDrawColor(r, vis ? 50 : 25, vis ? 195 : 90, vis ? 210 : 100, 255);
SDL_RenderFillRect(r, &dst);
SDL_Rect inner = {dst.x + 6, dst.y + 6, TILE_SIZE - 12, TILE_SIZE - 12};
SDL_SetRenderDrawColor(r, 15, 30, 40, 255);
SDL_RenderFillRect(r, &inner);
}
}
}
// 2. Enemies
for (int i = 0; i < max_enemies; i++) {
const Entity *e = &enemies[i];
if (!e->active || !map->visible[e->y][e->x]) continue;
SDL_Rect dst = {e->x * TILE_SIZE + 3, e->y * TILE_SIZE + 3, TILE_SIZE - 6, TILE_SIZE - 6};
if (ren->tex_enemies) {
SDL_RenderCopy(r, ren->tex_enemies, NULL, &dst);
} else {
if (e->type == ENTITY_DRAGON)        SDL_SetRenderDrawColor(r, 235, 55, 45, 255);
else if (e->type == ENTITY_SKELETON) SDL_SetRenderDrawColor(r, 220, 220, 230, 255);
else                                 SDL_SetRenderDrawColor(r, 85, 195, 75, 255);
SDL_RenderFillRect(r, &dst);
}
}
// 3. Player
if (player->active) {
SDL_Rect dst = {player->x * TILE_SIZE + 2, player->y * TILE_SIZE + 2, TILE_SIZE - 4, TILE_SIZE - 4};
if (ren->tex_player) {
SDL_RenderCopy(r, ren->tex_player, NULL, &dst);
} else {
SDL_SetRenderDrawColor(r, 250, 205, 55, 255);
SDL_RenderFillRect(r, &dst);
}
}
// 4. Bottom HUD Bar & Window Title Status
SDL_Rect hud = {0, MAP_HEIGHT * TILE_SIZE, SCREEN_WIDTH, HUD_HEIGHT};
SDL_SetRenderDrawColor(r, 22, 25, 34, 255);
SDL_RenderFillRect(r, &hud);
SDL_Color hp_col = game_over ? (SDL_Color){220, 50, 50, 255} : (SDL_Color){65, 210, 95, 255};
draw_bar(r, 16, MAP_HEIGHT * TILE_SIZE + 18, 220, 26, (float)player->hp / player->max_hp, hp_col);
char title_buf[180];
snprintf(title_buf, sizeof(title_buf),
"Roguelike-C | Floor:%d | Lv:%d (XP:%d) | HP:%d/%d | %s",
floor_level, level, xp, player->hp, player->max_hp, log_msg);
SDL_SetWindowTitle(ren->window, title_buf);
SDL_RenderPresent(r);
}
void renderer_cleanup(Renderer *ren) {
if (ren->tex_player)  SDL_DestroyTexture(ren->tex_player);
if (ren->tex_tileset) SDL_DestroyTexture(ren->tex_tileset);
if (ren->tex_enemies) SDL_DestroyTexture(ren->tex_enemies);
if (ren->sdl_ren)     SDL_DestroyRenderer(ren->sdl_ren);
if (ren->window)      SDL_DestroyWindow(ren->window);
IMG_Quit();
SDL_Quit();
}
