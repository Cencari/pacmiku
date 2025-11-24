#include <raylib.h>
#include "load_map.h"
#include "ghost.h"
#include "time.h"

void basic_ghost_mov(ghost* g, char* map){
    int x = g->position.x;
    int y = g->position.y;
    if(*( map + (x) + MAX_COLUMNS * (y)) == 'T'){
        if(x == 39){
            g->position.x = 0;
        }
        if(x == 0){
            g->position.x = 39;
        }
        if(y == 0){
            g->position.y = 19;
        }
        if(y == 19){
            g->position.y = 0;
        }
        g->key = (g->key+2)/4;
    }
    switch (g->key)
    {
    case 0:
        if(*( map + (x+1) + MAX_COLUMNS * (y)) == '#') {break;}
        g->position.x += 1;
        break;
    case 1:
        if(*( map + (x) + MAX_COLUMNS * (y+1)) == '#') {break;}
        g->position.y += 1;
        break;
    case 2:
        if(*( map + (x-1) + MAX_COLUMNS * (y)) == '#') {break;}
        g->position.x -= 1;
        break;
    case 3:
        if(*( map + (x) + MAX_COLUMNS * (y-1)) == '#') {break;}
        g->position.y -= 1;
        break;
    default:
        break;
    }
}
//funções de drawing
void draw_ghost(ghost* g){
    for(int i = 0; i < 4; i++){
        //DrawTextureV(g[i].tex, (Vector2){g[i].position.x * 40, g[i].position.y * 40}, WHITE);
    }
}
void load_ghosts(ghost* g){
    g[0].tex[0] = LoadTexture("teto/teto_d.png");
    g[0].tex[1] = LoadTexture("teto/teto_s.png");
    g[0].tex[2] = LoadTexture("teto/teto_a.png");
    g[0].tex[3] = LoadTexture("teto/teto_w.png");
    g[1].tex[0] = LoadTexture("rin/rin_d.png");
    g[1].tex[1] = LoadTexture("rin/rin_s.png");
    g[1].tex[2] = LoadTexture("rin/rin_a.png");
    g[1].tex[3] = LoadTexture("rin/rin_w.png");
    g[2].tex[0] = LoadTexture("gumi/gumi_d.png");
    g[2].tex[1] = LoadTexture("gumi/gumi_s.png");
    g[2].tex[2] = LoadTexture("gumi/gumi_a.png");
    g[2].tex[3] = LoadTexture("gumi/gumi_w.png");
    g[3].tex[0] = LoadTexture("ai/ai_d.png");
    g[3].tex[1] = LoadTexture("ai/ai_s.png");
    g[3].tex[2] = LoadTexture("ai/ai_a.png");
    g[3].tex[3] = LoadTexture("ai/ai_w.png");
}
void unload_ghost_sprites(ghost* ghosts){
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            UnloadTexture(ghosts[i].tex[j]);
    }
    }
}
