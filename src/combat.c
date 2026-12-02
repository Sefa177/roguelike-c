#include "combat.h"
#include <stdio.h>
#include <stdlib.h>
void combat_attack(Entity *attacker, Entity *defender, Entity *player, char *log_buf) {
(void)player;
int crit = (rand() % 100 < 15) ? 2 : 0;
int raw = attacker->atk + crit - defender->def;
int dmg = raw > 1 ? raw : 1;
defender->hp -= dmg;
if (defender->hp <= 0) {
defender->hp = 0;
defender->active = false;
snprintf(log_buf, MAX_LOG_MSG, "%s struck %s for %d dmg and defeated it!",
attacker->name, defender->name, dmg);
} else {
snprintf(log_buf, MAX_LOG_MSG, "%s -> %s (%d dmg%s | HP: %d)",
attacker->name, defender->name, dmg, crit ? " CRIT!" : "", defender->hp);
}
}
