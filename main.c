//bibliotecas oficiais
#include <string.h>
#include <stdio.h>
#include <raylib.h>
//funções locais
#include "play.h"
#include "load_map.h"
#include "pacman.h"
#include "ghost.h"

//definições
#define WIDTH 1600
#define HEIGHT 840


int main(void){
    pacman pacmiku;
    ghost ghosts[4];
    ghost r_ghost;
    ghost y_ghost;
    ghost b_ghost;
    ghost g_ghost;
    map_objects obj;
    int pellets;

    char** map;                 //matriz de ponteiros do mapa
    int key = 0;                //buffer que guarda a tecla do usuario
    bool hit_wall = true;       //booleano que sinaliza se o pacman bateu em uma parede
    int score = 0;              //pontuação do jogador

    map = (char**) malloc(sizeof(char*) * 20);
    for(int i = 0; i < 20; i++){
        *(map+i) = (char*) malloc(sizeof(char) * 40);
    }
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            if((i == 0 || i == 19 || j == 0 || j == 39)){
                *(*(map+i)+j) = '#';
            }
            else{
                *(*(map+i)+j) = '.';
            }
        }
    }
    *(*(map+1)+1) = 'P';
    *(*(map+1)) = 'T';
    *(*(map+1)+39) = 'T';
    //abre a janela do jogo
    InitWindow(WIDTH, HEIGHT, "pacmiku");
    SetTargetFPS(60);
    loadsprites(ghosts, &obj);
    loadmiku(&pacmiku);
    find_ini_pos(map, &pacmiku);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {  
        // 1. eventos
        user_input(&pacmiku, map, &key, &hit_wall);
        if(hit_wall == false) user_key(&pacmiku, map, &key, &hit_wall);
        eat_pellet(&pacmiku, map, &score);
        // 2. Update positions
        // 3. Drawing
        BeginDrawing();
            draw_stationary(map, &obj);
            drawpacman(&pacmiku, &key);
            draw_hud(score);
            ClearBackground(BLACK);
        EndDrawing();
        
    }

    //unload a textura da memoria
    //unloadsprites(&pacmiku, &r_ghost, &y_ghost, &b_ghost, &g_ghost);
    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}
