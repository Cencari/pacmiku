#include <string.h>
#include <stdio.h>
#include <raylib.h>
#define LARGURA 800
#define ALTURA 800

struct ghost
{
    
};

int main(void){
    FILE *map;
    char map_name[100];

    //Load of arquive map
    DrawText("Selecione o arquivo", 400, 400, 18, WHITE);
    fgets(map_name, 100, map);
    map = fopen(map_name, "r");
    
    InitWindow(LARGURA, ALTURA, "Pacmiku");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {  
        // 1, Event Handling
        // 2. Update Positions
        // 3. Drawing

        BeginDrawing();
        ClearBackground(WHITE);
        DrawCircleSector();
        EndDrawing();
    }
    
}

void user_input(void){
    if(IsKeyDown(KEY_RIGHT)){
            
        }
        if(IsKeyDown(KEY_LEFT)){
            
        }
        if(IsKeyDown(KEY_UP)){
            
        }
        if (IsKeyDown(KEY_DOWN))
        {
            
        }
}