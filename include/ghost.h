#ifndef GHOST_H
#define GHOST_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <stddef.h>
#include <limits.h>
#include <math.h>

#include <raylib.h>

#include "error_codes.h"
#include "load_map.h"


#define RIGHT 0
#define DOWN 1
#define LEFT 2
#define UP 3
#define STOP 4

typedef struct ghost{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[4];
    int key;
    bool hit_wall;
}ghost;


void unload_ghost_sprites(ghost* ghosts);
void draw_ghost(ghost* ghost_entity, float power_time);
void load_ghosts(ghost* ghost_entity);
int ghost_mov(ghost *restrict ghost_entity, const char *restrict map);
int decision(float raw_actual_x, float raw_actual_y, const char *restrict map, int last_move, int *restrict next_move);


#endif
