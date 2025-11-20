//bibliotecas oficiais
#include <string.h>
#include <stdio.h>
#include <raylib.h>
//funções locais
#include "play.h"
#include "load_map.h"

//definições
#define WIDTH 1600
#define HEIGHT 840


typedef struct ghost{
    Vector2 position;
    Vector2 position_initial;
    Texture2D tex;              //textura
}ghost;

typedef struct pacman{
    Vector2 position;
    Vector2 position_initial;
    Texture2D tex;              //textura
}pacman;


int main(void){
    pacman pacmiku;
    ghost r_ghost;
    ghost y_ghost;
    ghost b_ghost;
    ghost g_ghost;
    int map[20][40];
    int key;
    int score = 0;
    
    //abre a janela do jogo
    InitWindow(WIDTH, HEIGHT, "pacmiku");

    SetTargetFPS(60);
    loadsprites(pacmiku, r_ghost, y_ghost, b_ghost, g_ghost);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {  
        // 1. Event Handling
        user_input(&pacmiku, map, pacmiku.position.x, pacmiku.position.y);
        eat_pellet(&pacmiku, map, &score);
        // 2. Update positions
        // 3. Drawing
        game();
        BeginDrawing();
            draw_stationary(map);
            ClearBackground(BLACK);
        EndDrawing();
        
    }

    //unload a textura da memoria
    unloadsprites(pacmiku, r_ghost, y_ghost, b_ghost, g_ghost);
    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}
