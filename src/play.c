#include "play.h"
#include "load_map.h"
#include <raylib.h>
#include <stdio.h>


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
void draw_score(int score){
    char str_score[7];
    sprintf(str_score, "%d", score);
    DrawText(str_score, 800, 800, 24, WHITE);
}
void draw_caption(ghost* g, map_objects obj, Font vocaloid, int life){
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
void find_ini_pos(char* map, pacman* p, ghost* g){
    int num = 0;
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'P'){
                p->position = p->ini_pos = (Vector2) {j,i};
            }
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'F'){
                g[num].position = g[num].ini_pos = (Vector2) {j,i};
                num++;
            }
        }
    }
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
    CloseWindow;
}

