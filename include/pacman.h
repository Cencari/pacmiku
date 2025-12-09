#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>
#include "load_map.h"
#include "defines.h"
#include "error_codes.h"

//funções de movimento
void user_input(pacman* p, char* map);
void user_key(pacman* p, char* map);
void eat_pellet(pacman* p, char* map, unsigned int* score, unsigned short int* total_pellets, float* power_time);  //desaparece com os pellets
//funções sobre textura
void draw_pacman(pacman *p);                           //desenha o pacman no mapa
int load_miku(pacman* p);                                       //faz o load da textura na gpu
void unload_miku(pacman* p);
#endif
