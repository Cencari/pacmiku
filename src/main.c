//bibliotecas oficiais
#include <string.h>
#include <stdio.h>
#include <raylib.h>
//funções locais
#include "play.h"
#include "load_map.h"
#include "pacman.h"
#include "ghost.h"

//definições
#define WIDTH 1600
#define HEIGHT 840
#define Hatsune_pink (Color) {252, 79, 184, 255}

typedef struct resources
{
    Vector2 mousePoint;
    Font vocaloid;
    Texture2D menu_button;
} resources;


void game(char*, resources*, pacman* pacmiku, ghost* ghosts, map_objects* obj);
int main(void){
    int choice = 0;
    char* map;                 //matriz de ponteiros do mapa
    
    load_map("mapas/mapa1.txt", &map);
    


    //abre a janela do jogo
    InitWindow(WIDTH, HEIGHT, "pacmiku");

    resources res;
    pacman pacmiku;
    ghost ghosts[4];
    map_objects obj;

    load_miku(&pacmiku);
    load_ghosts(ghosts);
    loadsprites(&obj);

    res.menu_button = LoadTexture("sprites/menu_button1.png");
    res.vocaloid = LoadFontEx("resources/VOC-RE.ttf", 100, 0, 0);
    SetTargetFPS(60);

    while (!WindowShouldClose()) //todo o programa roda aqui
    {
    res.mousePoint = GetMousePosition();
    Rectangle menu_buttons[4];
    int selection = 0;
    if(IsKeyPressed(KEY_DOWN)){

    }
    if(IsKeyPressed)
    for(int i = 0; i < 4; i++){
        menu_buttons[i].height = 80;
        menu_buttons[i].width = 480;
        menu_buttons[i].x = (WIDTH - menu_buttons[i].width)/2;
        menu_buttons[i].y = (HEIGHT - menu_buttons[i].height - 280)/2 + 140*i;
    }
    if(CheckCollisionPointRec(res.mousePoint, menu_buttons[0])){
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){game(map, &res, &pacmiku, ghosts, &obj);}
    }
    if(CheckCollisionPointRec(res.mousePoint, menu_buttons[1])){
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
    }
    if(CheckCollisionPointRec(res.mousePoint, menu_buttons[2])){
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
    }
    if(CheckCollisionPointRec(res.mousePoint, menu_buttons[3])){
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
    }
    BeginDrawing();
        ClearBackground(BLACK);
        for(int i = 0; i < 4; i++){
            DrawTexture(res.menu_button, menu_buttons[i].x, menu_buttons[i].y, WHITE);
        }
        DrawTextEx(res.vocaloid,"NEW GAME", (Vector2) {menu_buttons[0].x + 95, menu_buttons[0].y + 14}, 56, 2, Hatsune_pink);
        DrawTextEx(res.vocaloid,"LOAD MAP", (Vector2) {menu_buttons[1].x + 95, menu_buttons[1].y + 14}, 56, 2, Hatsune_pink);
        DrawTextEx(res.vocaloid,"BEST SCORES", (Vector2) {menu_buttons[2].x + 15, menu_buttons[2].y + 14}, 56, 2, Hatsune_pink);
        DrawTextEx(res.vocaloid,"EXIT", (Vector2) {menu_buttons[3].x + 180, menu_buttons[3].y + 14}, 56, 2, Hatsune_pink);
    EndDrawing();
    }
    
    unload_map(&map);

    exit_game(&pacmiku, &obj, ghosts);
    
    return 0;
}

void game(char* map, resources* res, pacman* pacmiku, ghost* ghosts, map_objects* obj){

    pacmiku->key = 0;                //buffer que guarda a tecla do usuario
    pacmiku->hit_wall = true;        //booleano que sinaliza se o pacman bateu em uma parede
    int score = 0;                  //pontuação do jogador
    short int life = 3;                       //vidas do jogador
    int level = 1;                      //level do mapa
    int total_pellets = 0;          //total de pellets do mapa
    int key_selection = 0;
    short int count = 0;

    find_ini_pos(map, pacmiku, ghosts);
    count_pellets(map, &total_pellets);
    
    while(!WindowShouldClose()){
        // 1. eventos
        if(GetKeyPressed() == KEY_TAB) {key_selection = 1;}
        if(key_selection != KEY_TAB){
            user_input(pacmiku, map);
            if(pacmiku->hit_wall == false) user_key(pacmiku, map);
            eat_pellet(pacmiku, map, &score, &total_pellets);
            for(int i = 0; i < 4; i++){
                basic_ghost_mov(&ghosts[i], map);
            }
        }
        if(key_selection == 1){
            Rectangle menu_buttons[5];
            for(int i = 0; i < 5; i++){
                    menu_buttons[i].height = 80;
                    menu_buttons[i].width = 480;
                    menu_buttons[i].x = (WIDTH - menu_buttons[i].width)/2;
                    menu_buttons[i].y = (menu_buttons[i].height)+ 140*i;
            }
            while (true)
            {
                if(CheckCollisionPointRec(res->mousePoint, menu_buttons[0])){
                    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){game(map, res, pacmiku, ghosts, obj);}
                }
                if(CheckCollisionPointRec(res->mousePoint, menu_buttons[1])){
                    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
                }
                if(CheckCollisionPointRec(res->mousePoint, menu_buttons[2])){
                    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
                }
                if(CheckCollisionPointRec(res->mousePoint, menu_buttons[3])){
                    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){exit_game(pacmiku, obj, ghosts);}
                }
                if(CheckCollisionPointRec(res->mousePoint, menu_buttons[4])){
                    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){break;}
                }
                BeginDrawing();
                    ClearBackground(BLACK);
                    draw_stationary(map, obj);
                    draw_pacman(pacmiku);
                    draw_ghost(ghosts);
                    draw_score(score);
                    draw_caption(ghosts, *obj, res->vocaloid, life);
                    DrawRectangle(0, 0, WIDTH, HEIGHT, (Color){0, 0, 0, 128});
                    for(int i = 0; i < 5; i++){
                        DrawTexture(res->menu_button, menu_buttons[i].x, menu_buttons[i].y, WHITE);
                    }
                    DrawTextEx(res->vocaloid,"NEW GAME", (Vector2) {menu_buttons[0].x + 120, menu_buttons[0].y + 14}, 56, 2, Hatsune_pink);
                    DrawTextEx(res->vocaloid,"LOAD GAME", (Vector2) {menu_buttons[1].x + 120, menu_buttons[1].y + 14}, 56, 2, Hatsune_pink);
                    DrawTextEx(res->vocaloid,"SAVE GAME", (Vector2) {menu_buttons[2].x + 120, menu_buttons[2].y + 14}, 56, 2, Hatsune_pink);
                    DrawTextEx(res->vocaloid,"EXIT GAME", (Vector2) {menu_buttons[3].x + 120, menu_buttons[3].y + 14}, 56, 2, Hatsune_pink);
                    DrawTextEx(res->vocaloid,"RETURN", (Vector2) {menu_buttons[4].x + 120, menu_buttons[4].y + 14}, 56, 2, Hatsune_pink);
                EndDrawing();
            }
        }
        BeginDrawing();
            ClearBackground(BLACK);
            draw_stationary(map, obj);
            draw_pacman(pacmiku);
            draw_ghost(ghosts);
            draw_score(score);
            draw_caption(ghosts, *obj, res->vocaloid, life);
        EndDrawing();
    }
}

