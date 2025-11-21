#include "pacman.h"
#include <raylib.h>

void eat_pellet(pacman* p, char** map, int* score){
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

void user_input(pacman* p, char** map, int x, int y, int* key){
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && *(*(map+x+1)+y) != '#')  *key = 1;
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && *(*(map+x-1)+y) != '#')   *key = 2;
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && *(*(map+x)+y-1) != '#')     *key = 3;
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && *(*(map+x)+y+1) != '#')   *key = 4;
}
void user_key(int* key, pacman* p){
    switch (*key)
    {
    case 1:
        p->position.x += 1;
        break;
    case 2:
        p->position.x -= 1;
        break;
    case 3:
        p->position.y -= 1;
        break;
    case 4:
        p->position.y += 1;
        break;
    default:
        break;
    }
}

void drawpacman(pacman *p){
    DrawTextureV(p->tex, p->position, WHITE);
}