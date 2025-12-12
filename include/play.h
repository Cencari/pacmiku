#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include <stdio.h>
#include "ghost.h"
#include "pacman.h"
#include "save_game.h"
#include "error_codes.h"

#define HATSUNE_PINK (Color) {252, 79, 184, 255}
#define MOVE_INTERVAL 0.25f
#define save_file "data/save"
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840

typedef struct resources
{
    Font vocaloid;
    Texture2D menu_button;
} resources;

typedef struct map_objects{
    Texture2D wall;
    Texture2D pellet;
    Texture2D power_pellet;
    Texture2D portal;
    Texture2D scallion;
} map_objects;

void loadsprites(map_objects* obj);
void unloadsprites(map_objects* obj);
void close_game(pacman* p, map_objects* obj, ghost* g);
int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, unsigned int* score);
void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);

#endif
