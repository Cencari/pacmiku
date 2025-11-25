#ifndef STRUCT_H
#define STRUCT_H
#include <raylib.h>
//definições
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840
#define HATSUNE_PINK (Color) {252, 79, 184, 255}
#define MAX_ROWS 20
#define MAX_COLUMNS 40

#define save_file "data/save"
#define map_file "mapas/mapa1.txt"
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
    Vector2 mousePoint;
    Font vocaloid;
    Texture2D menu_button;
} resources;

typedef struct pacman{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[8];
    Texture2D tex_stop[4];
    bool hit_wall;
    int key;
    bool walking;
}pacman;

typedef struct ghost{
    Vector2 position;
    Vector2 ini_pos;
    Texture2D tex[4];
    int key;
    bool hit_wall;
}ghost;

#endif