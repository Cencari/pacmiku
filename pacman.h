#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>
typedef struct pacman{
    Vector2 position;
    Vector2 position_initial;
    Texture2D tex;
}pacman;

void user_input(pacman* p, char** map, int x, int y, int* key);
void eat_pellet(pacman* p, char** map, int* score);
void drawpacman(pacman *p);
void user_key(int* key, pacman* p);

#endif