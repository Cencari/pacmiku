#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>
typedef struct pacman{
    Vector2 position;
    Vector2 position_initial;
    Texture2D tex;
}pacman;

void user_input(pacman* p, char map[20][40], int x, int y);
void eat_pellet(pacman* p, char map[20][40], int* score);
void drawpacman(pacman *p);

#endif