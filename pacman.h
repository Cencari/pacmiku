#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>


typedef struct pacman{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[4];
}pacman;

void user_input(pacman* p, char** map, int* key, bool* hitwall);
void user_key(pacman* p, char** map, int* key, bool* hitwall);
void eat_pellet(pacman* p, char** map, int* score);
void find_ini_pos(char** map, pacman* pacmiku);
//funções sobre textura
void drawpacman(pacman *p, int* key); //desenha o pacman no mapa
void loadmiku(pacman* p);             //faz o load da textura na gpu

#endif