#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>


void loadsprites(pacman p, ghost r, ghost b, ghost y, ghost g);
void unloadsprites(pacman p, ghost r, ghost b, ghost y, ghost g);
void user_input(pacman* p);
void eat_pellet(pacman* p, int** map, int* score);
void draw_stationary(int** map);

#endif PLAY_H