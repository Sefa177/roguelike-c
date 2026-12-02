#include "input.h"
InputCommand input_poll(void) {
SDL_Event ev;
while (SDL_PollEvent(&ev)) {
if (ev.type == SDL_QUIT) return CMD_QUIT;
if (ev.type == SDL_KEYDOWN && ev.key.repeat == 0) {
switch (ev.key.keysym.sym) {
case SDLK_w: case SDLK_UP:         return CMD_MOVE_UP;
case SDLK_s: case SDLK_DOWN:       return CMD_MOVE_DOWN;
case SDLK_a: case SDLK_LEFT:       return CMD_MOVE_LEFT;
case SDLK_d: case SDLK_RIGHT:      return CMD_MOVE_RIGHT;
case SDLK_SPACE: case SDLK_PERIOD: return CMD_WAIT;
case SDLK_e: case SDLK_RETURN:     return CMD_DESCEND;
case SDLK_r:                       return CMD_RESTART;
case SDLK_ESCAPE: case SDLK_q:     return CMD_QUIT;
default: break;
}
}
}
return CMD_NONE;
}
