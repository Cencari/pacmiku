#ifndef STRUCT_H
#define STRUCT_H
#include <raylib.h>
#include <math.h>
//definições
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840
#define HATSUNE_PINK (Color) {252, 79, 184, 255}
#define MAX_ROWS 20
#define MAX_COLUMNS 40
#define MOVE_INTERVAL 0.25f

#define save_file "data/save"

//structs
typedef struct map_objects{
    Texture2D wall;
    Texture2D pellet;
    Texture2D power_pellet;
    Texture2D portal;
    Texture2D scallion;
} map_objects;

typedef struct resources
{
    Font vocaloid;
    Texture2D menu_button;
} resources;

typedef struct pacman{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[8];
    Texture2D tex_stop[4];
    int key;
    bool walking;
    bool hit_wall;
    bool is_dead;
    unsigned char lives;
}pacman;

typedef struct ghost{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[4];
    int key;
    bool hit_wall;
}ghost;

#endif