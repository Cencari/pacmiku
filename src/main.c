//bibliotecas oficiais
#include <string.h>
#include <stdio.h>
#include <raylib.h>
//funções locais
#include "play.h"
#include "load_map.h"
#include "pacman.h"
#include "ghost.h"
#include "save_game.h"
#include "defines.h"
#include "best_scores.h"

int main(void){
    //abre a janela do jogo
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "pacmiku");

    resources res;
    pacman pacmiku;
    pacmiku.hit_wall = false;
    pacmiku.lives = 3;
    pacmiku.key = 0;
    ghost ghost_entity[4];
    map_objects obj;
    char* map = NULL;
    char map_path[MAX_FILEPATH_SIZE];
    bool selected_map = false;

    load_miku(&pacmiku);
    load_ghosts(ghost_entity);
    loadsprites(&obj);

    res.menu_button = LoadTexture("sprites/menu_button1.png");
    res.vocaloid = LoadFontEx("resources/VOC-RE.ttf", 100, 0, 0);
    SetTargetFPS(60);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {
    Rectangle menu_buttons[4];
    for(int i = 0; i < 4; i++){
        menu_buttons[i].height = 80;
        menu_buttons[i].width = 480;
        menu_buttons[i].x = (WINDOW_WIDTH - menu_buttons[i].width)/2;
        menu_buttons[i].y = (float) ((WINDOW_HEIGHT - (int) menu_buttons[i].height- 280)/2 + 140*i);
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[0])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
<<<<<<< Updated upstream
            
            if(selected_map){
                game_while(map, &res, &pacmiku, ghost_entity, &obj);
            }
                else{
                load_map("maps/mapa1.txt", &map);
                game_while(map, &res, &pacmiku, ghost_entity, &obj);
=======
            while(!WindowShouldClose()){
                if(CheckCollisionPointRec(GetMousePosition(), (Rectangle){400, 400, 160, 40})){
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        register_name = true;
                        break;
                    }
                }
                if(CheckCollisionPointRec(GetMousePosition(), (Rectangle){1200, 400, 160, 40})){
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        register_name = false;
                        break;
                    }
                }
                BeginDrawing();
                    ClearBackground(BLACK);
                    DrawRectangleRounded((Rectangle){300, 400, 200, 65}, 10, 10, PINK);
                    DrawRectangleRounded((Rectangle){1080, 400, 200, 65}, 10, 10, PINK);
                    if(register_name)
                    DrawTextEx(res.vocaloid, "Do you want to register your name again?", (Vector2) {(float)(1600 - MeasureText("Do you want to register your name again?", 70))/2,140.0}, 70, 2, WHITE);
                    else
                    DrawTextEx(res.vocaloid, "Do you want to register your name?", (Vector2) {(float)(1600 - MeasureText("Do you want to register your name?", 70))/2,140.0}, 70, 2, WHITE);
                    DrawTextEx(res.vocaloid, "Yes", (Vector2) {(float)(400 - MeasureText("Yes", 65)/2), 400}, 65, 2, WHITE);
                    DrawTextEx(res.vocaloid, "No", (Vector2) {(float)(1180 - MeasureText("No", 65)/2), 400}, 65, 2, WHITE);
                EndDrawing();
            }
            if(register_name){
                name_selection(temp_name, MAX_NAME_SIZE, res);
                create_record(&user, temp_name);
            }
            if(selected_map){
                game_while(map, &res, &pacmiku, ghost_entity, &obj, data, user, map_path);
            }
                else{
                load_map("maps/mapa1.txt", &map);
                game_while(map, &res, &pacmiku, ghost_entity, &obj, data, user, map_path);
>>>>>>> Stashed changes
            }
        }
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[1])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(selected_map == true){
                unload_map(&map);
                directory_manager(&map, map_path);
            }
            else {
                directory_manager(&map, map_path);
                selected_map = true;
            }
        }
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[2])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            best_score(res);
        }
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[3])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            close_game(&pacmiku, &obj, ghost_entity);
        }
    }
    BeginDrawing();
        ClearBackground(BLACK);
        for(int i = 0; i < 4; i++){
            DrawTextureV(res.menu_button, (Vector2){menu_buttons[i].x, menu_buttons[i].y}, WHITE);
        }
        DrawTextEx(res.vocaloid,"NEW GAME", (Vector2) {menu_buttons[0].x + 95, menu_buttons[0].y + 14}, 56, 2, HATSUNE_PINK);
        DrawTextEx(res.vocaloid,"LOAD MAP", (Vector2) {menu_buttons[1].x + 95, menu_buttons[1].y + 14}, 56, 2, HATSUNE_PINK);
        DrawTextEx(res.vocaloid,"BEST SCORES", (Vector2) {menu_buttons[2].x + 15, menu_buttons[2].y + 14}, 56, 2, HATSUNE_PINK);
        DrawTextEx(res.vocaloid,"EXIT", (Vector2) {menu_buttons[3].x + 180, menu_buttons[3].y + 14}, 56, 2, HATSUNE_PINK);
    EndDrawing();
    }
    
    unload_map(&map);

    close_game(&pacmiku, &obj, ghost_entity);
    
    return 0;
}
