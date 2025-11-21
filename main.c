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
    ghost r_ghost;
    ghost y_ghost;
    ghost b_ghost;
    ghost g_ghost;
    char** map;
    int key;
    int score = 0;
    
    //abre a janela do jogo
    InitWindow(WIDTH, HEIGHT, "pacmiku");
    load_map("mapa1", map);
    SetTargetFPS(60);
    loadsprites(&pacmiku, &r_ghost, &y_ghost, &b_ghost, &g_ghost);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {  
        // 1. Event Handling
        user_input(&pacmiku, map, pacmiku.position.x, pacmiku.position.y);
        eat_pellet(&pacmiku, map, &score);
        // 2. Update positions
        // 3. Drawing
        BeginDrawing();
            draw_stationary(map);
            drawpacman(&pacmiku);
            ClearBackground(BLACK);
        EndDrawing();
        
    }

    //unload a textura da memoria
    //unloadsprites(&pacmiku, &r_ghost, &y_ghost, &b_ghost, &g_ghost);
    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}
