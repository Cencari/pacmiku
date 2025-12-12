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
#include "best_scores.h"

void name_selection(char* name_buffer, int max_size, resources res);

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
    bool selected_map = false;
    bool register_name = false;

    SAVE* data = NULL;
    RECORD* user = NULL;

    char temp_name[MAX_NAME_SIZE] = {0};

    load_save_game(save_file, &data);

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
            while(!WindowShouldClose()){
                if(CheckCollisionPointRec(GetMousePosition(), (Rectangle){400, 400, 160, 40})){
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        register_name = true;
                        break;
                    }
                }
                if(CheckCollisionPointRec(GetMousePosition(), (Rectangle){1200, 400, 160, 40})){
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        break;
                    }
                }
                BeginDrawing();
                    ClearBackground(BLACK);
                    DrawTextEx(res.vocaloid, "Do you want to register your name?", (Vector2) {(float)(1600 - MeasureText("Do you want to register your name?", 56))/2,120.0}, 56, 2, WHITE);
                    DrawTextEx(res.vocaloid, "Yes", (Vector2) {400, 400}, 40, 2, WHITE);
                    DrawTextEx(res.vocaloid, "No", (Vector2) {1200, 400}, 40, 2, WHITE);
                EndDrawing();
            }
            if(register_name){
                name_selection(temp_name, MAX_NAME_SIZE, res);
                create_record(&user, temp_name);
            }
            if(selected_map){
                game_while(map, &res, &pacmiku, ghost_entity, &obj, data, user);
            }
                else{
                load_map("maps/mapa1.txt", &map);
                game_while(map, &res, &pacmiku, ghost_entity, &obj, data, user);
            }
        }
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[1])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(selected_map == true){
                unload_map(&map);
                directory_manager(&map);
            }
            else {
                directory_manager(&map);
                selected_map = true;
            }
        }
    }
    if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[2])){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            best_score(res, data);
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

void name_selection(char* name_buffer, int max_size, resources res){
    name_buffer[0] = '\0'; 

    while(!WindowShouldClose()){
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && ((int)strlen(name_buffer) < max_size - 1)) {
                name_buffer[strlen(name_buffer)] = (char)key;
                name_buffer[strlen(name_buffer) + 1] = '\0';
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (strlen(name_buffer) > 0) {
                name_buffer[strlen(name_buffer) - 1] = '\0';
            }
        }

        if (IsKeyPressed(KEY_ENTER)) {
            if(strlen(name_buffer) > 0) break; 
        }
        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangleRounded((Rectangle){(WINDOW_WIDTH - 600)/2, 380, 600, 200}, (float) 0.1, 10, PINK);
            const char* title = "Digite o seu nome";
            Vector2 titleSize = MeasureTextEx(res.vocaloid, title, 42, 2);
            DrawTextEx(res.vocaloid, title, (Vector2) {(WINDOW_WIDTH - titleSize.x)/2, 400}, 42, 2, WHITE);
            Vector2 nameSize = MeasureTextEx(res.vocaloid, name_buffer, 40, 2);
            DrawTextEx(res.vocaloid, name_buffer, (Vector2) {(WINDOW_WIDTH - nameSize.x)/2, 480}, 40, 2, WHITE);
            DrawText(TextFormat("%d/%d", strlen(name_buffer), max_size - 1), 
                     (WINDOW_WIDTH + 600)/2 - 60, 550, 20, DARKGRAY);

        EndDrawing();
    }
}

