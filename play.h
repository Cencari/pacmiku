#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include "ghost.h"
#include "pacman.h"

void loadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g);
void unloadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g);
void draw_stationary(char map[20][40]);

#endif