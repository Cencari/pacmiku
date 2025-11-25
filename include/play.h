#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include <stdio.h>
#include "ghost.h"
#include "pacman.h"
#include "save_game.h"
#include "error_codes.h"
#include "struct.h"

void loadsprites(map_objects* obj);
void unloadsprites(map_objects* obj);

void count_pellets(char* map, int* total_pellets);

void draw_stationary(char* map, map_objects* obj);
void draw_score(unsigned int score);
void draw_caption(map_objects obj, Font vocaloid, int life);
int find_ini_pos(char* map, pacman* p, ghost* g);                 //encontra a posição inicial do pacman e fantasmas

void exit_game(pacman* p, map_objects* obj, ghost* g);

int menu_pause(resources* res, char* map, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, char life, unsigned int score);
int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);
void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);
#endif
