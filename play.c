#include "play.h"
#include <raylib.h>


void loadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g){
    //caso dê erro o programa continua mas o sprite virá vazio
    p->tex = LoadTexture("sprites/pacman.png");
    r->tex = LoadTexture("sprites/red.png");
    b->tex = LoadTexture("sprites/blue.png");
    y->tex = LoadTexture("sprites/yellow.png");
    g->tex = LoadTexture("sprites/green.png");
}

void unloadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g){
    UnloadTexture(p->tex);
    UnloadTexture(r->tex);
    UnloadTexture(y->tex);
    UnloadTexture(b->tex);
    UnloadTexture(g->tex);
}


void draw_stationary(char** map){
    Vector2 position;
    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 40; j++){
            switch (*(*(map+i)+j))
            {
            case '.':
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

