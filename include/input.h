#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <SDL2/SDL.h>

typedef enum {
    CMD_NONE = 0,
    CMD_MOVE_UP,
    CMD_MOVE_DOWN,
    CMD_MOVE_LEFT,
    CMD_MOVE_RIGHT,
    CMD_WAIT,
    CMD_DESCEND,
    CMD_RESTART,
    CMD_QUIT
} InputCommand;

InputCommand input_poll(void);

#endif
