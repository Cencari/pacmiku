#include <stdio.h>
#include <raylib.h>
#include "best_scores.h"
#include "utils.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840

static int draw_score(resources res);

void best_score(resources res){
    while(!WindowShouldClose()){
        draw_score(res);
    }
    return; 
}
static int draw_score(resources res){
    BeginDrawing();
        ClearBackground(BLUE);
        DrawTextEx(res.vocaloid, "Best players' scores", (Vector2){80.0,40.0}, 40, 2, HATSUNE_PINK);
        if(gamer == NULL){
            DrawTextEx(res.vocaloid, "NO WINNERS HERE ):", (Vector2) {(float)(1600 - MeasureText("NO WINNERS HERE ):", 56))/2, (840 - 56)/2}, 56, 2, WHITE);
        }
        else{
            for(int i = 0; gamer+i != NULL; i++){
                DrawTextEx(res.vocaloid, gamer->name, (Vector2){20, (float) (40*i)}, 56, 2, WHITE);
                DrawTextEx(res.vocaloid, TextFormat("%d", gamer->score), (Vector2){100, (float) (40*i)}, 56, 2, WHITE);
            }
        }
    EndDrawing();
    free(gamer);
    return 0;
}