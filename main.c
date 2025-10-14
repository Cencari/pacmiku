#include <string.h>
#include <stdio.h>
#include <raylib.h>
#define LARGURA 1600
#define ALTURA 840

typedef struct ghost{
    Vector2 position;
    Image im;
    Texture2D tex;
} ghost;

int main(void){
    ghost r_ghost;

    //Load of arquive map
    
    
    InitWindow(LARGURA, ALTURA, "pacmiku");
    r_ghost.position = (Vector2) {400, 400};
    r_ghost.im = LoadImage("images/red64.png");
    UnloadImage(r_ghost.im);
    r_ghost.tex = LoadTextureFromImage(r_ghost.im);

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {  
        // 1, Event Handling
        // 2. Update Positions
        // 3. Drawing

        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexture(r_ghost.tex, r_ghost.position.x, r_ghost.position.y, WHITE);
        EndDrawing();
    }
    return 0;
}

void user_input(void){
    if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)){
            
        }
    if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)){
            
        }
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)){
            
        }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)){
            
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