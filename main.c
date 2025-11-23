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

void game(char**, Font);

int main(void){
    int choice = 0;
    char** map;                 //matriz de ponteiros do mapa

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
    *(*(map+18)+1) = 'F';
    *(*(map+18)+2) = 'F';
    *(*(map+18)+3) = 'F';
    *(*(map+18)+4) = 'F';


    //abre a janela do jogo
    InitWindow(WIDTH, HEIGHT, "pacmiku");

    Font vocaloid = LoadFontEx("resources/VOC-RE.ttf", 40, 0, 0);

    SetTargetFPS(60);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {
        if(choice == 0){
            game(map, vocaloid);
            break;
        }
    }

    //unload a textura da memoria
    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}

void game(char** map, Font vocaloid){
    pacman pacmiku;
    ghost ghosts[4];
    map_objects obj;

    pacmiku.key = 0;                //buffer que guarda a tecla do usuario
    pacmiku.hit_wall = true;        //booleano que sinaliza se o pacman bateu em uma parede
    int score = 0;                  //pontuação do jogador
    int life = 3;                       //vidas do jogador
    int level = 1;                      //level do mapa
    int total_pellets = 0;          //total de pellets do mapa
    loadsprites(&obj);
    load_miku(&pacmiku);
    load_ghosts(ghosts);

    find_ini_pos(map, &pacmiku, ghosts);
    for(int i = 0; i < 4; i++){
        ghosts[i].key = time(NULL) % 4;
    }

    count_pellets(map, &total_pellets);
    
    while(!WindowShouldClose()){
        // 1. eventos
        user_input(&pacmiku, map);
        if(pacmiku.hit_wall == false) user_key(&pacmiku, map);
        eat_pellet(&pacmiku, map, &score, &total_pellets);

        for(int i = 0; i < 4; i++){
            basic_ghost_mov(&ghosts[i], map);
        }
        // 2. Update positions
        // 3. Drawing
        BeginDrawing();
            draw_stationary(map, &obj);
            draw_pacman(&pacmiku);
            draw_ghost(ghosts);
            draw_score(score);
            draw_caption(ghosts, obj, vocaloid, life);
            ClearBackground(BLACK);
        EndDrawing();
    }
    unload_ghost_sprites(ghosts);
    unload_miku(&pacmiku);
    unloadsprites(&obj);
}