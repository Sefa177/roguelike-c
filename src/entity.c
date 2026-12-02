#include "entity.h"
#include "combat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void entity_init_player(Entity *player, int x, int y) {
player->active = true;
player->type = ENTITY_PLAYER;
snprintf(player->name, sizeof(player->name), "Knight");
player->x = x;
player->y = y;
player->max_hp = 35;
player->hp = 35;
player->atk = 7;
player->def = 2;
player->xp_reward = 0;
}
void entity_spawn_enemies(Entity enemies[], int max_enemies, const DungeonMap *map, int floor_level, int px, int py) {
for (int i = 0; i < max_enemies; i++) enemies[i].active = false;
int target_count = 6 + floor_level * 2;
if (target_count > max_enemies) target_count = max_enemies;
int spawned = 0;
for (int tries = 0; tries < 400 && spawned < target_count; tries++) {
int r_idx = 1 + rand() % (map->room_count > 1 ? map->room_count - 1 : 1);
Room r = map->rooms[r_idx];
int ex = r.x + rand() % r.w;
int ey = r.y + rand() % r.h;
if ((ex == px && ey == py) || (ex == map->stairs_x && ey == map->stairs_y)) continue;
if (entity_at(enemies, max_enemies, ex, ey) != -1) continue;
Entity *e = &enemies[spawned++];
e->active = true;
e->x = ex;
e->y = ey;
int roll = rand() % 100;
if (floor_level >= 3 && roll < 20) {
e->type = ENTITY_DRAGON;
snprintf(e->name, sizeof(e->name), "Crimson Dragon");
e->max_hp = 24 + floor_level * 3;
e->atk = 8 + floor_level;
e->def = 3;
e->xp_reward = 35;
} else if (roll < 55) {
e->type = ENTITY_SKELETON;
snprintf(e->name, sizeof(e->name), "Skeleton Guard");
e->max_hp = 14 + floor_level * 2;
e->atk = 5 + floor_level;
e->def = 1;
e->xp_reward = 18;
} else {
e->type = ENTITY_GOBLIN;
snprintf(e->name, sizeof(e->name), "Goblin Scout");
e->max_hp = 9 + floor_level;
e->atk = 4 + (floor_level / 2);
e->def = 0;
e->xp_reward = 10;
}
e->hp = e->max_hp;
}
}
int entity_at(const Entity enemies[], int max_enemies, int x, int y) {
for (int i = 0; i < max_enemies; i++) {
if (enemies[i].active && enemies[i].x == x && enemies[i].y == y) {
return i;
}
}
return -1;
}
void entity_update_ai(Entity enemies[], int max_enemies, Entity *player, const DungeonMap *map, char *log_buf) {
for (int i = 0; i < max_enemies; i++) {
Entity *e = &enemies[i];
if (!e->active || !player->active) continue;
int dx = player->x - e->x;
int dy = player->y - e->y;
int dist = abs(dx) + abs(dy);
if (dist == 1) {
combat_attack(e, player, player, log_buf);
continue;
}
if (dist <= 7 && map->visible[e->y][e->x]) {
int step_x = (dx != 0) ? (dx > 0 ? 1 : -1) : 0;
int step_y = (dy != 0) ? (dy > 0 ? 1 : -1) : 0;
if (abs(dx) >= abs(dy) && map_is_walkable(map, e->x + step_x, e->y) &&
entity_at(enemies, max_enemies, e->x + step_x, e->y) == -1) {
e->x += step_x;
} else if (map_is_walkable(map, e->x, e->y + step_y) &&
entity_at(enemies, max_enemies, e->x, e->y + step_y) == -1) {
e->y += step_y;
}
}
}
}
