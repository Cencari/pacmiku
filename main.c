//bibliotecas oficiais
#include <string.h>
#include <stdio.h>
#include <raylib.h>

//funções locais

//definições
#define LARGURA 1600
#define ALTURA 840


typedef struct ghost{
    Vector2 posicao;
    Vector2 posicao_inicial;
    int vel;                    //velocidade
    Texture2D tex;              //textura
}ghost;

typedef struct pacman{
    Vector2 posicao;
    Vector2 posicao_inicial;   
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

    int key;
    
    //abre a janela do jogo
    InitWindow(LARGURA, ALTURA, "pacmiku");

    pacman.tex = LoadTexture("sprites/pacman.png");
    r_ghost.tex = LoadTexture("sprites/red.png");
    b_ghost.tex = LoadTexture("sprites/blue.png");
    y_ghost.tex = LoadTexture("sprites/yellow.png");
    g_ghost.tex = LoadTexture("sprites/green.png");

    SetTargetFPS(60);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {  
        // 1. Event Handling
        user_input(&pacman);
        // 2. Update posicaos
        // 3. Drawing
        game();
        BeginDrawing();
            ClearBackground(BLACK);
            hud();
            DrawTextureV(pacman.tex, pacman.posicao, WHITE);
            DrawTextureV(r_ghost.tex, r_ghost.posicao, WHITE);
        EndDrawing();
        
    }

    //unload a textura da memoria
    UnloadTexture(pacman.tex);
    UnloadTexture(r_ghost.tex);
    UnloadTexture(y_ghost.tex);
    UnloadTexture(b_ghost.tex);
    UnloadTexture(g_ghost.tex);

    //fecha o jogo :)
    CloseWindow();
    
    return 0;
}

void user_input(pacman* p){
    if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))  p->posicao.x += 40;
    if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))   p->posicao.x -= 40;
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))     p->posicao.y -= 40;
    if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))   p->posicao.y += 40;
}