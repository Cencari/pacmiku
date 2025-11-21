#ifndef GHOST_H
#define GHOST_H
#include <raylib.h>

typedef struct ghost{
    Vector2 position;
    Vector2 position_initial;
    Texture2D tex;
}ghost;

#endif