#ifndef ENTITY_H
#define ENTITY_H

#include <stdbool.h>
#include "config.h"
#include "map.h"

typedef enum {
    ENTITY_PLAYER = 0,
    ENTITY_GOBLIN,
    ENTITY_SKELETON,
    ENTITY_DRAGON
} EntityType;

typedef struct {
    bool active;
    EntityType type;
    char name[24];
    int x, y;
    int hp, max_hp;
    int atk;
    int def;
    int xp_reward;
} Entity;

void entity_init_player(Entity *player, int x, int y);
void entity_spawn_enemies(Entity enemies[], int max_enemies, const DungeonMap *map, int floor_level, int px, int py);
int  entity_at(const Entity enemies[], int max_enemies, int x, int y);
void entity_update_ai(Entity enemies[], int max_enemies, Entity *player, const DungeonMap *map, char *log_buf);

#endif
