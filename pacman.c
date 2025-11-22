#include "pacman.h"
#include <raylib.h>

void eat_pellet(pacman* p, char** map, int* score){
    int x = p->position.x;
    int y = p->position.y;
    switch (*(*(map + y) + x))
    {
    case '.':
        *score += 10;
        *(*(map + y) + x) = ' ';
        break;
    case 'o':
        *score += 50;
        *(*(map + y) + x) = ' ';
        break;
    default:
        break;
    }
}
//funções sobre o movimento do pacman
void user_input(pacman* p, char** map, int* key, bool* hit_wall){
    int x = p->position.x;
    int y = p->position.y;
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && *(*(map + y) + x + 1) != '#')  { *key = 0; *hit_wall = false; };
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && *(*(map + y + 1) + x) != '#')   { *key = 1; *hit_wall = false; };
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && *(*(map + y) + x - 1) != '#')   { *key = 2; *hit_wall = false; };
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && *(*(map + y - 1) + x) != '#')     { *key = 3; *hit_wall = false; };
}
void user_key(pacman* p, char** map, int* key, bool* hit_wall){
    int x = p->position.x;
    int y = p->position.y;
    if(*(*(map+y)+x) == 'T'){
        if(x == 39){
            p->position.x = 0;
        }
        if(x == 0){
            p->position.x = 39;
        }
        if(y == 0){
            p->position.y = 19;
        }
        if(y == 19){
            p->position.y = 0;
        }
        *key = *key+2/4;
}
    switch (*key)
    {
    case 0:
        if(*(*(map+y)+x+1) == '#'){ *hit_wall = true; break; }
        p->position.x += 1;
        break;
    case 1:
        if(*(*(map+y+1)+x) == '#'){ *hit_wall = true; break; }
        p->position.y += 1;
        break;
    case 2:
        if(*(*(map+y)+x-1) == '#'){ *hit_wall = true; break; }
        p->position.x -= 1;
        break;
    case 3:
        if(*(*(map+y-1)+x) == '#'){ *hit_wall = true; break; }
        p->position.y -= 1;
        break;
    default:
        break;
    }
}
void find_ini_pos(char** map, pacman* pacmiku){
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            if(*(*(map+i)+j) == 'P'){
                pacmiku->position.x = pacmiku->ini_pos.x = j;
                pacmiku->position.y = pacmiku->ini_pos.y = i;
                return;
            }
        }
    }
}
//funções sobre a textura e desenho do pacman
void drawpacman(pacman *p, int* key){
    Vector2 reg;
    reg.x = p->position.x * 40;
    reg.y = p->position.y * 40;
    DrawTextureV(p->tex[*key], reg, WHITE);
}
void loadmiku(pacman* p){
    p->tex[0] = LoadTexture("sprites/pacman/pacman_d.png");
    p->tex[1] = LoadTexture("sprites/pacman/pacman_s.png");
    p->tex[2] = LoadTexture("sprites/pacman/pacman_a.png");
    p->tex[3] = LoadTexture("sprites/pacman/pacman_w.png");
}