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
#include "ghost.h"

#define MAX_POINTS 40

static int reduce_chance_to_go_back(unsigned int *restrict possibilities, int last_move);
static int not_going_into_wall(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map);
static int chasing_pacman(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map, unsigned int *restrict total_points);
static int reduce_chance_to_go_ghosts(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map);
static int choosing_move(const unsigned int *restrict possibilities, int *restrict next_move);


int ghost_mov(ghost *restrict ghost_entity, const char *restrict map)
{
    if(ghost_entity == NULL) {return EINVAL;}
    if(map == NULL) {return EINVAL;}

    int error_check = 0;
    int next_move = STOP;

    error_check = decision(ghost_entity->position.x, ghost_entity->position.y, map, ghost_entity->key, &next_move);
    if(error_check != 0) {return error_check;}

    switch(next_move)
    {
        case RIGHT:
            ghost_entity->key = RIGHT;
            ghost_entity->position.x += 1;
            break;
        case LEFT:
            ghost_entity->key = LEFT;
            ghost_entity->position.x -= 1;
            break;
        case DOWN:
            ghost_entity->key = DOWN;
            ghost_entity->position.y += 1;
            break;
        case UP:
            ghost_entity->key = UP;
            ghost_entity->position.y -= 1;
            break;
        default:
            ghost_entity->key = STOP;
            break;
    }

    return 0;
}


void load_ghosts(ghost* g){
    g[0].tex[0] = LoadTexture("sprites/teto/teto_d.png");
    g[0].tex[1] = LoadTexture("sprites/teto/teto_s.png");
    g[0].tex[2] = LoadTexture("sprites/teto/teto_a.png");
    g[0].tex[3] = LoadTexture("sprites/teto/teto_w.png");
    g[1].tex[0] = LoadTexture("sprites/rin/rin_d.png");
    g[1].tex[1] = LoadTexture("sprites/rin/rin_s.png");
    g[1].tex[2] = LoadTexture("sprites/rin/rin_a.png");
    g[1].tex[3] = LoadTexture("sprites/rin/rin_w.png");
    g[2].tex[0] = LoadTexture("sprites/gumi/gumi_d.png");
    g[2].tex[1] = LoadTexture("sprites/gumi/gumi_s.png");
    g[2].tex[2] = LoadTexture("sprites/gumi/gumi_a.png");
    g[2].tex[3] = LoadTexture("sprites/gumi/gumi_w.png");
    g[3].tex[0] = LoadTexture("sprites/ia/ia_d.png");
    g[3].tex[1] = LoadTexture("sprites/ia/ia_s.png");
    g[3].tex[2] = LoadTexture("sprites/ia/ia_a.png");
    g[3].tex[3] = LoadTexture("sprites/ia/ia_w.png");
}
void unload_ghost_sprites(ghost* ghosts){
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            UnloadTexture(ghosts[i].tex[j]);
        }
    }
}
//funções de drawing
void draw_ghost(ghost* g, float power_time){
    Color color_to_use = WHITE;
    if (power_time > 0.0f)
        color_to_use = BLUE;
    if(g->key == STOP)
        DrawTextureV(g->tex[0], (Vector2){g->position.x * 40, g->position.y * 40}, color_to_use);
    else
        DrawTextureV(g->tex[g->key], (Vector2){g->position.x * 40, g->position.y * 40}, color_to_use);
}

int decision(const float raw_actual_x, const float raw_actual_y, const char *restrict map, const int last_move, int *restrict next_move)
{
    if(last_move < 0 || last_move > 4) {return EINVAL;}
    if ((size_t) raw_actual_x <= 0 || (size_t) raw_actual_y <= 0) {return EINVAL;}
    if((size_t) raw_actual_x >= MAX_COLUMNS - 1 || (size_t) raw_actual_y >= MAX_ROWS - 1) {return EINVAL;}
    if (map == NULL) {return EINVAL;}

    int error_check = 0;
    unsigned int total_points = 0;


    size_t actual_x = (size_t) raw_actual_x;
    size_t actual_y = (size_t) raw_actual_y;

    unsigned int possibilities[4] = {MAX_POINTS/4, MAX_POINTS/4, MAX_POINTS/4, MAX_POINTS/4};

    error_check = reduce_chance_to_go_back(possibilities, last_move);
    if(error_check != 0){return error_check;}

    error_check = reduce_chance_to_go_ghosts(possibilities, actual_x, actual_y, map);
    if(error_check != 0){return error_check;}

    error_check = not_going_into_wall(possibilities, actual_x, actual_y, map);
    if(error_check != 0){return error_check;}

    error_check = chasing_pacman(possibilities, actual_x, actual_y, map, &total_points);
    if(error_check != 0){return error_check;}

    error_check = choosing_move(possibilities, next_move);
    if(error_check != 0){return error_check;}
    
    return 0;
}


static int reduce_chance_to_go_back(unsigned int *restrict possibilities, int last_move)
{
    if(last_move < 0 || last_move > 4) {return EINVAL;}
    if(possibilities == NULL) {return EINVAL;}

    
    if(last_move == RIGHT){possibilities[LEFT] = 1;}
    if(last_move == DOWN){possibilities[UP] = 1;}
    if(last_move == LEFT){possibilities[RIGHT] = 1;}
    if(last_move == UP){possibilities[DOWN] = 1;}

    return 0;
}


static int not_going_into_wall(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map)
{
    if(possibilities == NULL) {return EINVAL;}
    if(map == NULL) {return EINVAL;}
    if(actual_x >= MAX_COLUMNS - 1 || actual_y >= MAX_ROWS - 1){return EINVAL;}
    if(actual_x <= 0 || actual_y <= 0){return EINVAL;}


    if(*(map + actual_y * MAX_COLUMNS + actual_x + 1) == '#'){possibilities[RIGHT] = 0;}
    if(*(map + (actual_y + 1) * MAX_COLUMNS + actual_x) == '#'){possibilities[DOWN] = 0;}
    if(*(map + actual_y * MAX_COLUMNS + actual_x - 1) == '#'){possibilities[LEFT] = 0;}
    if(*(map + (actual_y - 1) * MAX_COLUMNS + actual_x) == '#'){possibilities[UP] = 0;}

    return 0;

}


static int reduce_chance_to_go_ghosts(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map)
{
    if(possibilities == NULL) {return EINVAL;}
    if(map == NULL) {return EINVAL;}
    if(actual_x >= MAX_COLUMNS - 1 || actual_y >= MAX_ROWS - 1){return EINVAL;}
    if(actual_x <= 0 || actual_y <= 0){return EINVAL;}


    if(*(map + actual_y * MAX_COLUMNS + actual_x + 1) == 'F'){possibilities[RIGHT] = possibilities[RIGHT] / 2 + possibilities[RIGHT] % 2;}
    if(*(map + (actual_y + 1) * MAX_COLUMNS + actual_x) == 'F'){possibilities[DOWN] = possibilities[DOWN] / 2 + possibilities[DOWN] % 2;}
    if(*(map + actual_y * MAX_COLUMNS + actual_x - 1) == 'F'){possibilities[LEFT] = possibilities[LEFT] / 2 + possibilities[LEFT] % 2;}
    if(*(map + (actual_y - 1) * MAX_COLUMNS + actual_x) == 'F'){possibilities[UP] = possibilities[UP] / 2 + possibilities[UP] % 2;}

    return 0;

}


static int chasing_pacman(unsigned int *restrict possibilities, size_t actual_x, size_t actual_y, const char *restrict map, unsigned int *restrict total_points)
{
    if(possibilities == NULL) {return EINVAL;}
    if(map == NULL) {return EINVAL;}
    if(actual_x >= MAX_COLUMNS - 1 || actual_y >= MAX_ROWS - 1){return EINVAL;}
    if(actual_x <= 0 || actual_y <= 0){return EINVAL;}

    unsigned int isPacman_nearby = STOP;

    *total_points = possibilities[RIGHT] + possibilities[DOWN] + possibilities[LEFT] + possibilities[UP];

    if(*(map + actual_y * MAX_COLUMNS + actual_x + 1) == 'P'){isPacman_nearby = RIGHT;}
    if(*(map + (actual_y + 1) * MAX_COLUMNS + actual_x) == 'P'){isPacman_nearby = DOWN;}
    if(*(map + actual_y * MAX_COLUMNS + actual_x - 1) == 'P'){isPacman_nearby = LEFT;}
    if(*(map + (actual_y - 1) * MAX_COLUMNS + actual_x) == 'P'){isPacman_nearby = UP;}


    if(*total_points > MAX_POINTS/2 && isPacman_nearby != STOP)
    {
        for(int i = 0; i < 4; i++) {possibilities[i] = possibilities[i] / 2 + possibilities[i] % 2;}
        *total_points = possibilities[RIGHT] + possibilities[DOWN] + possibilities[LEFT] + possibilities[UP];
    }

    if(isPacman_nearby != STOP) {possibilities[isPacman_nearby] = MAX_POINTS - *total_points;}

    return 0;
}

static int choosing_move(const unsigned int *restrict possibilities, int *restrict next_move)
{
    if(possibilities == NULL) {return EINVAL;}
    if(next_move == NULL) {return EINVAL;}
    
    *next_move = STOP;
    unsigned int total_points = possibilities[RIGHT] + possibilities[DOWN] + possibilities[LEFT] + possibilities[UP];
    if(total_points == 0) {return 0;}

    unsigned int random_number = (unsigned int) rand() % total_points;

    if(random_number < possibilities[RIGHT]) {*next_move = RIGHT; return 0;} 
    random_number -= possibilities[RIGHT];

    if(random_number < possibilities[DOWN]) {*next_move = DOWN; return 0;}
    random_number -= possibilities[DOWN];

    if(random_number < possibilities[LEFT]) {*next_move = LEFT; return 0;}
    random_number -= possibilities[LEFT];

    if(random_number <= possibilities[UP]) {*next_move = UP; return 0;}

    *next_move = STOP;

    return 0;
}


#undef MAX_POINTS
