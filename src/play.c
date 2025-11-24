#include "play.h"
#include "load_map.h"
#include <raylib.h>
#include <stdio.h>
#include "error_codes.h"

#define HATSUNE_PINK (Color) {252, 79, 184, 255}

void loadsprites(map_objects* obj){
    //caso dê erro o programa continua mas o sprite virá vazio
    obj->pellet = LoadTexture("sprites/ball.png");
    obj->scallion = LoadTexture("sprites/scallion.png");
    obj->power_pellet = LoadTexture("sprites/power_pellet.png");
    obj->portal = LoadTexture("sprites/portal.png");
}
void unloadsprites(map_objects* obj){
    UnloadTexture(obj->pellet);
    UnloadTexture(obj->scallion);
    UnloadTexture(obj->power_pellet);
    UnloadTexture(obj->portal);
}

void draw_stationary(char* map, map_objects* obj){
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            switch (*( map + (j) + MAX_COLUMNS * (i)))
            {
            case '.':
                DrawTexture(obj->pellet, 40* j, 40 * i, GOLD);
                break;
            case '#':
                DrawRectangle(40*j, 40* i, 40, 40, BLUE);
                break;
            case 'o':
                DrawTexture(obj->power_pellet, 40*j, 40 * i, WHITE);
                break;
            case 'T':
                DrawRectangle(40*j, 40* i, 40, 40, PINK);
                break;
            default:
                break;
            }
        }
    }
}
void draw_score(unsigned int score){
    char str_score[6];
    sprintf(str_score, "%d", score % 100000);
    DrawText(str_score, 800, 800, 24, WHITE);
}
void draw_caption(map_objects obj, Font vocaloid, int life){
    for(int i = 0; i < life; i++){
        DrawTexture(obj.scallion, 20 + i*40, 800, WHITE);
    }
    DrawTextEx(vocaloid, "level 1", (Vector2) {1000, 810}, 20, 2, WHITE);
    DrawTextEx(vocaloid, "pellet", (Vector2) {1200, 810}, 20, 2, WHITE);
    DrawTexture(obj.pellet, 1280, 800, WHITE);
    DrawTextEx(vocaloid, "power",(Vector2) {1320, 810}, 20, 2, WHITE);
    DrawTexture(obj.power_pellet, 1380, 800, WHITE);
    DrawTextEx(vocaloid, "portal",(Vector2) {1420, 810}, 20, 2, WHITE);
    DrawTexture(obj.portal, 1500, 800, WHITE);
}
int find_ini_pos(char* map, pacman* p, ghost* g){
    int num = 0;
    int num1 = 0;
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'P'){
                p->position = p->ini_pos = (Vector2) {(float)j,(float)i};
                num1++;
            }
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'F'){
                g[num].position = g[num].ini_pos = (Vector2) {(float)j,(float)i};
                num++;
            }
        }
    }
    if(num == 0 || num1 == 0) {error_print(EFILEFORM); return EFILEFORM;}
}
void count_pellets(char* map, int* total_pellets){
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 40; j++)
        {
            if(*( map + (j) + MAX_COLUMNS * (i)) == '.') (*total_pellets)++;
        }
        
    }
    
}
void exit_game(pacman* p, map_objects* obj, ghost* g){
    unload_ghost_sprites(g);
    unload_miku(p);
    unloadsprites(obj);
    CloseWindow();
}
int menu_pause(resources* res, char* map, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, struct record_data* game_data){
    Rectangle* menu_buttons;
    res->mousePoint = GetMousePosition();
    menu_buttons = (Rectangle*) malloc(sizeof(Rectangle)*5);
    if(menu_buttons == NULL){
        error_print(ENOMEM);
        return ENOMEM;
    }
        for(int i = 0; i < 5; i++){
            (menu_buttons+i)->height = 80;
            (menu_buttons+i)->width = 480;
            (menu_buttons+i)->x = (WIDTH - (menu_buttons+i)->width)/2;
            (menu_buttons+i)->y = (float) ((int) ((menu_buttons+i)->height) + 140*i);
        }
    while(true){
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[0])){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
            }
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[1])){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
        }
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[2])){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
        }
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[3])){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){exit_game(pacmiku, obj, ghost_entity);break;}
        }
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[4])){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
        }
        BeginDrawing();
            ClearBackground(BLACK);
            draw_stationary(map, obj);
            draw_pacman(pacmiku);
            draw_ghost(ghost_entity);
            draw_score(game_data->max_score);
            draw_caption(*obj, res->vocaloid, game_data->life_count);
            DrawRectangle(0, 0, WIDTH, HEIGHT, (Color){0, 0, 0, 128});
            for(int i = 0; i < 5; i++){
                DrawTextureV(res->menu_button, (Vector2) {menu_buttons[i].x, menu_buttons[i].y}, WHITE);
            }
            DrawTextEx(res->vocaloid,"NEW GAME", (Vector2) {menu_buttons[0].x + 120, menu_buttons[0].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"LOAD GAME", (Vector2) {menu_buttons[1].x + 120, menu_buttons[1].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"SAVE GAME", (Vector2) {menu_buttons[2].x + 120, menu_buttons[2].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"EXIT GAME", (Vector2) {menu_buttons[3].x + 120, menu_buttons[3].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"RETURN", (Vector2) {menu_buttons[4].x + 120, menu_buttons[4].y + 14}, 56, 2, HATSUNE_PINK);
        EndDrawing();
    }
    free(menu_buttons);
    return 0;
}

