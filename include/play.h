#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include "ghost.h"
#include "pacman.h"
#include <stdio.h>
#include "save_game.h"

#define WIDTH 1600
#define HEIGHT 840

typedef struct map_objects{
    Texture2D wall;
    Texture2D pellet;
    Texture2D power_pellet;
    Texture2D portal;
    Texture2D scallion;
} map_objects;

typedef struct resources
{
    Vector2 mousePoint;
    Font vocaloid;
    Texture2D menu_button;
} resources;

void loadsprites(map_objects* obj);
void unloadsprites(map_objects* obj);

void count_pellets(char* map, int* total_pellets);

void draw_stationary(char* map, map_objects* obj);
void draw_score(int score);
void draw_caption(ghost* g, map_objects obj, Font vocaloid, int life);
void find_ini_pos(char* map, pacman* p, ghost* g);                 //encontra a posição inicial do pacman e fantasmas

void exit_game(pacman* p, map_objects* obj, ghost* g);

int menu_pause(resources* res, char* map, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, struct record_data* game_data);
#endif
