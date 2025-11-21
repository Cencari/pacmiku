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


void draw_stationary(char map[20][40]){
    Vector2 position;
    for(int j = 0; j < 20; j++){
        for(int i = 1; i < 40; i++){
            switch (map[i][j])
            {
            case '.':
                break;
            case '#':
                DrawRectangle(i, j, 20*(i + 1), 20*(j + 1), BLUE);
                break;
            case 'o':
                break;
            case 'T':
                DrawRectangle(i, j, 20*(i + 1), 20*(j + 1), PINK);
                break;
            default:
                break;
            }
        }
    }
}

