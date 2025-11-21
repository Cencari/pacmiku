#include "pacman.h"
#include <raylib.h>

void eat_pellet(pacman* p, char map[20][40], int* score){
    int x = p->position.x;
    int y = p->position.y;
    switch (map[x][y])
    {
    case '.':
        score += 10;
        break;
    case 'o':
        score += 50;
        break;
    default:
        break;
    }
}

void user_input(pacman* p, char map[20][40], int x, int y){
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && map[x+1][y] != '#')  p->position.x += 1;
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && map[x-1][y] != '#')   p->position.x -= 1;
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && map[x][y-1] != '#')     p->position.y -= 1;
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && map[x][y+1] != '#')   p->position.y += 1;
}

void drawpacman(pacman *p){
    DrawTextureV(p->tex, p->position, WHITE);
}