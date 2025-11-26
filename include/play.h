#ifndef PLAY_H
#define PLAY_H
#include <raylib.h>
#include <stdio.h>
#include "ghost.h"
#include "pacman.h"
#include "save_game.h"
#include "error_codes.h"
#include "defines.h"

void loadsprites(map_objects* obj);
void unloadsprites(map_objects* obj);

void exit_game(pacman* p, map_objects* obj, ghost* g);

int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);
void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj);

#endif
