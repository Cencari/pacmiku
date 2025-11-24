#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>
#include "load_map.h"


typedef struct pacman{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[8];
    Texture2D tex_stop[4];
    bool hit_wall;
    int key;
    bool walking;
}pacman;

//funções de movimento
void user_input(pacman* p, char* map);
void user_key(pacman* p, char* map);
void eat_pellet(pacman* p, char* map, unsigned int* score, int* total_pellets);             //desaparece com os pellets
//funções sobre textura
void draw_pacman(pacman *p);                           //desenha o pacman no mapa
void load_miku(pacman* p);                                       //faz o load da textura na gpu
void unload_miku(pacman* p);
#endif
