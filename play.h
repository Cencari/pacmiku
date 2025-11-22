#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include "ghost.h"
#include "pacman.h"
#include <stdio.h>

typedef struct map_objects{
    Texture2D wall;
    Texture2D pellet;
    Texture2D power_pellet;
    Texture2D portal;
} map_objects;

void loadsprites(ghost* ghosts, map_objects* obj);
void unloadsprites(pacman* p, ghost* r, ghost* b, ghost* y, ghost* g);
void draw_stationary(char** map, map_objects* obj);
void draw_hud(int score);

#endif