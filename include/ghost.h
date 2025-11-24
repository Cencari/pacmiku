#ifndef GHOST_H
#define GHOST_H
#include <raylib.h>
#include "time.h"


typedef struct ghost{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[4];
    int key;
    bool hit_wall;
}ghost;

void basic_ghost_mov(ghost* g, char* map);

void load_ghosts(ghost* ghosts);
void draw_ghost(ghost* g);
void unload_ghost_sprites(ghost* ghosts);



#endif
