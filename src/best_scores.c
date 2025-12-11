#include <stdio.h>
#include <raylib.h>
#include "best_scores.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840

static void draw_score(resources res);

void best_score(resources res){
    while(!WindowShouldClose()){
        draw_score(res);
    }
    return;
}
static void draw_score(resources res){
    BeginDrawing();
        ClearBackground(BLUE);
        DrawTextEx(res.vocaloid, "Best players' scores", (Vector2){80.0,40.0}, 40, 2, HATSUNE_PINK);
        if(true){
            DrawTextEx(res.vocaloid, "NO WINNERS HERE ):", (Vector2) {(1600 - MeasureText("NO WINNERS HERE ):", 56))/2, (840 - 56)/2}, 56, 2, WHITE);
        }
        else{
            for(int i = 0; i < 10; i++){
                DrawTextEx(res.vocaloid, "nome", (Vector2){20, (float) (40*i)}, 56, 2, WHITE);
            }
        }
    EndDrawing();
    return;
}