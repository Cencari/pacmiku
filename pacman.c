#include "pacman.h"
#include <raylib.h>

void eat_pellet(pacman* p, char** map, int* score, int* total_pellets){
    int x = p->position.x;
    int y = p->position.y;
    switch (*(*(map + y) + x))
    {
    case '.':
        *score += 10;
        *(*(map + y) + x) = ' ';
        (*total_pellets)--;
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
void user_input(pacman* p, char** map){
    int x = p->position.x;
    int y = p->position.y;
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && *(*(map + y) + x + 1) != '#')  { p->key = 0; p->hit_wall = false; };
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && *(*(map + y + 1) + x) != '#')   { p->key = 1; p->hit_wall = false; };
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && *(*(map + y) + x - 1) != '#')   { p->key = 2; p->hit_wall = false; };
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && *(*(map + y - 1) + x) != '#')     { p->key = 3; p->hit_wall = false; };
}
void user_key(pacman* p, char** map){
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
        p->key = (p->key+2)/4;
    }
    switch (p->key)
    {
    case 0:
        if(*(*(map+y)+x+1) == '#'){ p->hit_wall = true; break; }
        p->position.x += 1;
        break;
    case 1:
        if(*(*(map+y+1)+x) == '#'){ p->hit_wall = true; break; }
        p->position.y += 1;
        break;
    case 2:
        if(*(*(map+y)+x-1) == '#'){ p->hit_wall = true; break; }
        p->position.x -= 1;
        break;
    case 3:
        if(*(*(map+y-1)+x) == '#'){ p->hit_wall = true; break; }
        p->position.y -= 1;
        break;
    default:
        break;
    }
}
//funções sobre a textura e desenho do pacman
void draw_pacman(pacman *p){
    DrawTextureV(p->tex[p->key], (Vector2){p->position.x * 40, p->position.y * 40}, WHITE);
}
void load_miku(pacman* p){
    p->tex[0] = LoadTexture("sprites/pacman/pacman_d.png");
    p->tex[1] = LoadTexture("sprites/pacman/pacman_s.png");
    p->tex[2] = LoadTexture("sprites/pacman/pacman_a.png");
    p->tex[3] = LoadTexture("sprites/pacman/pacman_w.png");
}
void unload_miku(pacman* p){
    for(int i = 0; i < 4; i++){
        UnloadTexture(p->tex[i]);
    }
}