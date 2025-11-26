#include "pacman.h"
#include "load_map.h"
#include <raylib.h>

void eat_pellet(pacman* p, char* map, unsigned int* score, unsigned short int* total_pellets){
    int x = (int) p->position.x;
    int y = (int) p->position.y;
    switch (*( map + (x) + MAX_COLUMNS * (y)))
    {
    case '.':
        *score += 10;
        *( map + (x) + MAX_COLUMNS * (y)) = ' ';
        (*total_pellets)--;
        break;
    case 'o':
        *score += 50;
        *( map + (x) + MAX_COLUMNS * (y)) = ' ';
        break;
    default:
        break;
    }
}
//funções sobre o movimento do pacman
void user_input(pacman* p, char* map){
    int x = (int) p->position.x;
    int y = (int) p->position.y;
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && *( map + (x + 1) + MAX_COLUMNS * (y)) != '#')  { p->key = 0; p->hit_wall = false; };
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && *( map + (x) + MAX_COLUMNS * (y + 1)) != '#')   { p->key = 1; p->hit_wall = false; };
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && *( map + (x - 1) + MAX_COLUMNS * (y)) != '#')   { p->key = 2; p->hit_wall = false; };
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && *( map + (x) + MAX_COLUMNS * (y - 1)) != '#')     { p->key = 3; p->hit_wall = false; };
}

void user_key(pacman* p, char* map){
    int x = (int) p->position.x;
    int y = (int) p->position.y;
    if(*( map + (x) + MAX_COLUMNS * (y)) == 'T'){
        if(x == 39){
            p->position.x = 1;
        }
        if(x == 0){
            p->position.x = 38;
        }
        if(y == 0){
            p->position.y = 18;
        }
        if(y == 19){
            p->position.y = 1;
        }
        p->key = (p->key+2)/4;
    }
    switch (p->key)
    {
    case 0:
        if(*( map + (x+1) + MAX_COLUMNS * (y)) == '#'){ p->hit_wall = true; break; }
        p->position.x += 1;
        break;
    case 1:
        if(*( map + (x) + MAX_COLUMNS * (y+1)) == '#'){ p->hit_wall = true; break; }
        p->position.y += 1;
        break;
    case 2:
        if(*( map + (x-1) + MAX_COLUMNS * (y)) == '#'){ p->hit_wall = true; break; }
        p->position.x -= 1;
        break;
    case 3:
        if(*( map + (x) + MAX_COLUMNS * (y-1)) == '#'){ p->hit_wall = true; break; }
        p->position.y -= 1;
        break;
    default:
        break;
    }
}
//funções sobre a textura e desenho do pacman
void draw_pacman(pacman *p){
    if(p->hit_wall == true) {DrawTextureV(p->tex_stop[p->key], (Vector2){p->position.x * 40, p->position.y * 40}, WHITE); return;}
    if(p->walking == 0) {p->walking = 1;}
    else {p->walking = 0;}
    DrawTextureV(p->tex[p->key*2 + p->walking], (Vector2){p->position.x * 40, p->position.y * 40}, WHITE);
}

int load_miku(pacman* p){
    p->tex[0] = LoadTexture("sprites/miku/hatsune_d1.png");
    p->tex[1] = LoadTexture("sprites/miku/hatsune_d2.png");
    p->tex[2] = LoadTexture("sprites/miku/hatsune_s1.png");
    p->tex[3] = LoadTexture("sprites/miku/hatsune_s2.png");
    p->tex[4] = LoadTexture("sprites/miku/hatsune_a1.png");
    p->tex[5] = LoadTexture("sprites/miku/hatsune_a2.png");
    p->tex[6] = LoadTexture("sprites/miku/hatsune_w1.png");
    p->tex[7] = LoadTexture("sprites/miku/hatsune_w2.png");
    p->tex_stop[0] = LoadTexture("sprites/miku/hatsune_d_stop.png");
    p->tex_stop[1] = LoadTexture("sprites/miku/hatsune_s_stop.png");
    p->tex_stop[2] = LoadTexture("sprites/miku/hatsune_a_stop.png");
    p->tex_stop[3] = LoadTexture("sprites/miku/hatsune_w_stop.png");
    for(int i = 0; i < 8; i++){
        if(p->tex[i].id == 0){
            return EFILEFORM;
        }
    }
    for(int i = 0; i < 4; i++){
        if(p->tex_stop[i].id == 0){
            return EFILEFORM;
        }
    }
    return 0;
}

void unload_miku(pacman* p){
    for(int i = 0; i < 8; i++){
        UnloadTexture(p->tex[i]);
    }
    for(int i = 0; i < 4; i++){
        UnloadTexture(p->tex_stop[i]);
    }
}

