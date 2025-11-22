#include "play.h"
#include <raylib.h>
#include <stdio.h>


void loadsprites(ghost* ghosts, map_objects* obj){
    //caso dê erro o programa continua mas o sprite virá vazio
    ghosts[0].tex = LoadTexture("sprites/red.png");
    ghosts[1].tex = LoadTexture("sprites/blue.png");
    ghosts[2].tex = LoadTexture("sprites/yellow.png");
    ghosts[3].tex = LoadTexture("sprites/green.png");
    obj->pellet = LoadTexture("sprites/ball.png");
    
}

void unloadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g){
    UnloadTexture(r->tex);
    UnloadTexture(y->tex);
    UnloadTexture(b->tex);
    UnloadTexture(g->tex);
}

void draw_stationary(char** map, map_objects* obj){
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            switch (*(*(map+i)+j))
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
void draw_hud(int score){
    char str_score[7];
    sprintf(str_score, "%d", score);
    DrawText(str_score, 20, 800, 24, WHITE);
}
