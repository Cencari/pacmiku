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
    int vel;                    //velocidade
    Texture2D tex;              //textura

}ghost;

typedef struct pacman{
    Vector2 position;
    Vector2 position_initial;   
    int vel;                    //velocidade
    Texture2D tex;              //textura
    Texture2D* animacao;        //vetor de texturas
}pacman;

void user_input(pacman*);

int main(void){
    pacman pacman;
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

    while (!WindowShouldClose()) //todo o programa roda aqui
    {  
        // 1. Event Handling
        user_input(&pacman);
        // 2. Update positions
        // 3. Drawing
        game();
        BeginDrawing();
            ClearBackground(BLACK);
        EndDrawing();
        
    }

    //unload a textura da memoria

    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}
