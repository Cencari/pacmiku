#include "play.h"
#include <raylib.h>

typedef struct ghost{
    Vector2 position;
    Vector2 position_initial;
    int vel;                    //velocidade
    Texture2D tex;              //textura
}ghost;

typedef struct pacman{
    Vector2 position;
    Vector2 position_initial;   
    int vel;                    //velocidade
    Texture2D tex;              //textura
    Texture2D* animacao;        //vetor de texturas
}pacman;

void loadsprites(pacman p, ghost r, ghost b, ghost y, ghost g){
    //caso dê erro o programa continua mas o sprite virá vazio
    p.tex = LoadTexture("sprites/pacman.png");
    r.tex = LoadTexture("sprites/red.png");
    b.tex = LoadTexture("sprites/blue.png");
    y.tex = LoadTexture("sprites/yellow.png");
    g.tex = LoadTexture("sprites/green.png");

    return 0;
}

void unloadsprites(pacman p, ghost r, ghost b, ghost y, ghost g){
    UnloadTexture(p.tex);
    UnloadTexture(r.tex);
    UnloadTexture(y.tex);
    UnloadTexture(b.tex);
    UnloadTexture(g.tex);

    return 0;
}

void user_input(pacman* p){
    if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))  p->position.x += 1;
    if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))   p->position.x -= 1;
    if(IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))     p->position.y -= 1;
    if(IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))   p->position.y += 1;
}

void eat_pellet(pacman* p, int **map, int* score){
    int x = p->position.x;
    int y = p->position.y;
    if(map[x][y] == '.'){
        map[x][y] = 0;
        *score += 10;
    }
    if(map[x][y] == 'o'){
        map[x][y] = 0;
        *score += 50;
    }
}

void draw_stationary(int** map){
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