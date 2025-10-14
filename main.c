#include <string.h>
#include <stdio.h>
#include <raylib.h>
#define LARGURA 1600
#define ALTURA 840

typedef struct ghost{
    Vector2 position;
    Vector2 initial_position;
    int vel;                    //velocidade
    Texture2D tex;              //textura
} ghost;

typedef struct pacman{
    Vector2 position;
    Vector2 initial_position;   
    int vel;                    //velocidade
    Texture2D tex;              //textura
}pacman;

void user_input(ghost*);

int main(void){
    ghost r_ghost;
    ghost *p = &r_ghost;

    
    //abre a janela do jogo
    InitWindow(LARGURA, ALTURA, "pacmiku");

    r_ghost.position = (Vector2) {400, 400};
    r_ghost.tex = LoadTexture("imagens/red.png");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {  
        // 1, Event Handling
        user_input(p);
        // 2. Update Positions
        // 3. Drawing

        BeginDrawing();
            ClearBackground(BLACK);
            hud();
            DrawTexture(r_ghost.tex, r_ghost.position.x, r_ghost.position.y, WHITE);
        EndDrawing();
    }
    return 0;
}

void user_input(ghost* p){
    if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)){
            p->position.x += 10;
        }
    if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)){
            p->position.x -= 10;
        }
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)){
            p->position.y -= 10;
        }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)){
            p->position.y += 10;
        }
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
    DrawTexture(cebolinha1, 20, 800, WHITE);
    DrawTexture(cebolinha2, 100, 800, WHITE);
    DrawTexture(cebolinha3, 160, 800, WHITE);
}