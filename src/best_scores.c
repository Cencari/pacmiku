#include <stdio.h>
#include <raylib.h>
#include "best_scores.h"

void best_score(){
    //draw_scores();
    return;
}
void draw_scores(resources res){
    BeginDrawing();
        ClearBackground(BLACK);
        DrawTextEx(res.vocaloid, "Best player's scores", (Vector2){80.0,40.0}, 40, 2, HATSUNE_PINK);
        for(int i = 0; i < 10; i++){
            //todo lista
        }
    EndDrawing();
    return;
}