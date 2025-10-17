#include <string.h>
#include <stdio.h>
#include <raylib.h>
#define LARGURA 1600
#define ALTURA 840

typedef struct ghost{
    Vector2 posicao;
    Vector2 posicao_inicial;
    int vel;                    //velocidade
    Texture2D tex;              //textura
} ghost;

typedef struct pacman{
    Vector2 posicao;
    Vector2 posicao_inicial;   
    int vel;                    //velocidade
    Texture2D tex;              //textura
}pacman;

void user_input(ghost*);
void hud(void);

int main(void){
    ghost r_ghost;
    ghost *p = &r_ghost;
    int key;
    //int pontuacao;
    //int bloco[20][40];
    
    //abre a janela do jogo
    InitWindow(LARGURA, ALTURA, "pacmiku");

    r_ghost.posicao = (Vector2) {400, 400};
    r_ghost.tex = LoadTexture("imagens/red.png");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {  
        // 1, Event Handling
        user_input(p);
        // 2. Update posicaos
        // 3. Drawing

        BeginDrawing();
            ClearBackground(BLACK);
            hud();
            DrawTexture(r_ghost.tex, r_ghost.posicao.x, r_ghost.posicao.y, WHITE);
        EndDrawing();
    }
    return 0;
}

void user_input(ghost* p){
    if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))  p->posicao.x += 40;
    if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))   p->posicao.x -= 40;
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))     p->posicao.y -= 40;
    if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))   p->posicao.y += 40;
}
void open_file(void){
    FILE *map;
    char map_name[100];
    fgets(map_name, 100, stdin);
    map = fopen(map_name, "r");

    fclose(map);
}
void menu(void){
    BeginDrawing();
    DrawText("Iniciar novo jogo", 420, 100, 18, WHITE);
    EndDrawing();
}
void hud(void){
    Texture2D cebolinha1, cebolinha2, cebolinha3;
    cebolinha1 = cebolinha2 = cebolinha3 = LoadTexture("imagens/cebolinha.png");
    DrawTexture(cebolinha1, 40, 790, WHITE);
    DrawTexture(cebolinha2, 100, 800, WHITE);
    DrawTexture(cebolinha3, 160, 800, WHITE);
}