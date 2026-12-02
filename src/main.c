#include "game.h"
#include <stdio.h>
int main(int argc, char *argv[]) {
(void)argc;
(void)argv;
GameState game;
if (!game_init(&game)) {
fprintf(stderr, "Error: Failed to initialize Roguelike-C!\n");
return 1;
}
game_run(&game);
game_cleanup(&game);
return 0;
}
