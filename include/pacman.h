#ifndef PACMAN_H
#define PACMAN_H
#include <raylib.h>
#include "load_map.h"
#include "error_codes.h"

typedef struct pacman{
    Vector2 position;       //posicao atual do pacman no mapa
    Vector2 ini_pos;        //posicao inicial do pacman no mapa
    Texture2D tex[8];       //vetor de texturas do pacman se movimentando
    Texture2D tex_stop[4];  //vetor de texturas do pacman parado
    int key;                //buffer da tecla do usuario
    bool walking;           //true = pacman anda; false = pacman n anda
    bool hit_wall;          //true = pacman bateu na parede; false = pacman n bateu na parede
    bool is_dead;           //true = pacman morto; false = pacman n esta morto
    unsigned char lives;    //quantidade de vidas que o pacman possui no momemento
    unsigned int score;     //pontuação do pacman
}pacman;

//funções de movimento
void user_input(pacman* p, char* map);                  //recebe o input do usuário e armazena no buffer p->key
void user_key(pacman* p, char* map);                    //usa o buffer armazenado par movimentar continuamente o pacman
void eat_pellet(pacman* p, char* map, unsigned short int* total_pellets, float* power_time);  //desaparece com os pellets
//funções sobre textura
void draw_pacman(pacman *p);                            //desenha o pacman no mapa
int load_miku(pacman* p);                               //faz o load da textura na gpu
void unload_miku(pacman* p);                            //faz o unload da textura na gpu
#endif
