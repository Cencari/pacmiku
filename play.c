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

void user_input(pacman* p, char** map, int x, int y){
    if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && map[x+1][y] != '#')  p->position.x += 1;
    if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && map[x-1][y] != '#')   p->position.x -= 1;
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && map[x][y-1] != '#')     p->position.y -= 1;
    if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && map[x][y+1] != '#')   p->position.y += 1;
}

void eat_pellet(pacman* p, char** map, int* score){
    int x = p->position.x;
    int y = p->position.y;
    switch (map[x][y])
    {
    case '.':
        score += 10;
        break;
    case '#':
        break;
    case 'o':
        score += 50;
        break;
    case 'T':
        break;
    default:
        break;
    }
}

void draw_stationary(char** map){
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

