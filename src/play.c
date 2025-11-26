#include "play.h"
#include "load_map.h"
#include <raylib.h>
#include <stdio.h>
#include "error_codes.h"
#include "defines.h"

static int count_pellets(char* map, int* total_pellets);
static int find_ini_pos(char* map, pacman* p, ghost* g);
static void draw_stationary(char* map, map_objects* obj);
static void draw_score(unsigned int score);
static void draw_caption(map_objects obj, Font vocaloid, unsigned char life);
static void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);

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

static void draw_stationary(char* map, map_objects* obj){
    for(int i = 0; i < MAX_ROWS; i++){
        for(int j = 0; j < MAX_COLUMNS; j++){
            switch (*( map + (j) + MAX_COLUMNS * (i)))
            {
            case '.':
                DrawTexture(obj->pellet, MAX_COLUMNS * j, MAX_COLUMNS * i, GOLD);
                break;
            case '#':
                DrawRectangle(MAX_COLUMNS*j, MAX_COLUMNS* i, MAX_COLUMNS, MAX_COLUMNS, BLUE);
                break;
            case 'o':
                DrawTexture(obj->power_pellet, MAX_COLUMNS*j, MAX_COLUMNS * i, WHITE);
                break;
            case 'T':
                DrawRectangle(MAX_COLUMNS*j, MAX_COLUMNS* i, MAX_COLUMNS, MAX_COLUMNS, PINK);
                break;
            default:
                break;
            }
        }
    }
}

static void draw_score(unsigned int score){
    char str_score[6];
    sprintf(str_score, "%d", score % 100000);
    DrawText(str_score, 800, 800, 24, WHITE);
}

static void draw_caption(map_objects obj, Font vocaloid, unsigned char life){
    for(int i = 0; i < life; i++){
        DrawTexture(obj.scallion, MAX_ROWS + i*MAX_COLUMNS, 800, WHITE);
    }
    DrawTextEx(vocaloid, "level 1", (Vector2) {1000, 810}, MAX_ROWS, 2, WHITE);
    DrawTextEx(vocaloid, "pellet", (Vector2) {1200, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.pellet, 1280, 800, WHITE);
    DrawTextEx(vocaloid, "power",(Vector2) {1320, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.power_pellet, 1380, 800, WHITE);
    DrawTextEx(vocaloid, "portal",(Vector2) {1420, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.portal, 1500, 800, WHITE);
}

static int find_ini_pos(char* map, pacman* p, ghost* g){
    int num = 0;
    int num1 = 0;
    for(int i = 0; i < MAX_ROWS; i++){
        for(int j = 0; j < MAX_COLUMNS; j++){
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
    return 0;
}

static int count_pellets(char* map, int* total_pellets){
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLUMNS; j++)
        {
            if(*( map + (j) + MAX_COLUMNS * (i)) == '.') (*total_pellets)++;
        }
        
    }
    if(*total_pellets == 0){
        return EFILEFORM;
    }
    
}

void exit_game(pacman* p, map_objects* obj, ghost* g){
    unload_ghost_sprites(g);
    unload_miku(p);
    unloadsprites(obj);
    CloseWindow();
    exit(1);
}
static int menu_pause(resources* res, char* map, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, unsigned char life, unsigned int score){
    Rectangle* menu_buttons;
    res->mousePoint = GetMousePosition();
    menu_buttons = (Rectangle*) malloc(sizeof(Rectangle)*5);
    //unsigned char selected = 0;
    if(menu_buttons == NULL){
        error_print(ENOMEM);
        return ENOMEM;
    }
        for(int i = 0; i < 5; i++){
            (menu_buttons+i)->height = 80;
            (menu_buttons+i)->width = 480;
            (menu_buttons+i)->x = (WINDOW_WIDTH - (menu_buttons+i)->width/2);
            (menu_buttons+i)->y = (float) ((int) ((menu_buttons+i)->height) + 140*i);
        }
    while(true){
        if(CheckCollisionPointRec(res->mousePoint, menu_buttons[0])){
            //selected = 5;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                return 0;
            }
        }
        else if(CheckCollisionPointRec(res->mousePoint, menu_buttons[1])){
            //selected = 1;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                SAVE* save_data;
                load_save_game(save_file, &save_data);
                
                return 1;
            }
        }
        else if(CheckCollisionPointRec(res->mousePoint, menu_buttons[2])){
            //selected = 2;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                RECORD game_data;
                game_data.life_count = life;
                game_data.max_score = score;
                SAVE* save_data;
                update_save(save_file, save_data, game_data); 
                unload_save_game(save_file, &save_data);
            }
        }
        else if(CheckCollisionPointRec(res->mousePoint, menu_buttons[3])){
            //selected = 3;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){exit_game(pacmiku, obj, ghost_entity);}
        }
        else if(CheckCollisionPointRec(res->mousePoint, menu_buttons[4])){
            //selected = 4;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){return 4;}
        }
        else {
            //selected = 5;
        }
        BeginDrawing();
            ClearBackground(BLACK);
            draw_stationary(map, obj);
            draw_pacman(pacmiku);
            draw_ghost(ghost_entity);
            draw_score(score);
            draw_caption(*obj, res->vocaloid, life);
            DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0, 0, 0, 128});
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
int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj){
    pacmiku->key = 0;                               //buffer que guarda a tecla do usuario
    pacmiku->hit_wall = true;                       //booleano que sinaliza se o pacman bateu em uma parede
    unsigned short int total_pellets = 0;           //total de pellets do mapa
    unsigned int score = 0;
    unsigned char life = 3;

    if(find_ini_pos(map, pacmiku, ghost_entity) == EFILEFORM){
        return EFILEFORM;
    }
    if(count_pellets(map, &total_pellets) == EFILEFORM){
        return EFILEFORM;
    }
    
    while(!WindowShouldClose()){
        user_input(pacmiku, map);
        if(pacmiku->hit_wall == false) user_key(pacmiku, map);
        eat_pellet(pacmiku, map, &score, &total_pellets);
        for(int i = 0; i < 4; i++){
            ghost_mov(&ghost_entity[i], map);
        }
        if(GetKeyPressed() == KEY_TAB){
            switch (menu_pause(res, map, pacmiku, ghost_entity, obj, life, score))
            {
            case 0:
                return 0;
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            default:
                break;
            }
        }
        BeginDrawing();
            ClearBackground(BLACK);
            draw_stationary(map, obj);
            draw_pacman(pacmiku);
            draw_ghost(ghost_entity);
            draw_score(score);
            draw_caption(*obj, res->vocaloid, life);
        EndDrawing();
    }
    exit_game(pacmiku, obj, ghost_entity);
}

static void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj){
    int num = 0;
    while (num == 0)
    {
        num = game(map, res, pacmiku, ghost_entity, obj);
    }
    if(num == EFILEFORM){
        //to do
    }
}

static int menu_pause(resources* res, char* map, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, unsigned char life, unsigned int score){
    Rectangle* menu_buttons;
    menu_buttons = (Rectangle*) malloc(sizeof(Rectangle)*5);
    unsigned char selected = 0;
    if(menu_buttons == NULL){
        error_print(ENOMEM);
        return ENOMEM;
    }
        for(int i = 0; i < 5; i++){
            (menu_buttons+i)->height = 80;
            (menu_buttons+i)->width = 480;
            (menu_buttons+i)->x = (WINDOW_WIDTH - (menu_buttons+i)->width/2);
            (menu_buttons+i)->y = (float) ((int) ((menu_buttons+i)->height) + 140*i);
        }
    while(true){
        if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[0])){
            selected = 5;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                return 0;
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[1])){
            selected = 1;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                SAVE* save_data;
                load_save_game(save_file, &save_data);
                //to do
                return 1;
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[2])){
            selected = 2;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                RECORD game_data;
                game_data.life_count = life;
                game_data.max_score = score;
                SAVE* save_data;
                update_save(save_file, save_data, game_data); 
                unload_save_game(save_file, &save_data);
                //to do
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[3])){
            selected = 3;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){exit_game(pacmiku, obj, ghost_entity);}
            //to do
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_buttons[4])){
            selected = 4;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            //to do
                return 4;
            }
        }
        else {
            selected = 5;
        }
        BeginDrawing();
            DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0, 0, 0, 128});
            for(int i = 0; i < 5; i++){
                DrawTextureV(res->menu_button, (Vector2) {menu_buttons[i].x, menu_buttons[i].y}, WHITE);
            }
            DrawTextEx(res->vocaloid,"NEW GAME", (Vector2) {menu_buttons[0].x + 120, menu_buttons[0].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"LOAD GAME", (Vector2) {menu_buttons[1].x + 120, menu_buttons[1].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"SAVE GAME", (Vector2) {menu_buttons[2].x + 120, menu_buttons[2].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"EXIT GAME", (Vector2) {menu_buttons[3].x + 120, menu_buttons[3].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"RETURN", (Vector2) {menu_buttons[4].x + 120, menu_buttons[4].y + 14}, 56, 2, HATSUNE_PINK);
            if(selected <=4){
                DrawRectangle(menu_buttons[selected].x, menu_buttons[selected].y, 400, 400, GOLD); //to do
            }
        EndDrawing();
    }
    free(menu_buttons);
    return 0;
}
