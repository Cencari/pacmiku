#include <stdio.h>
#include <raylib.h>
#include "best_scores.h"
#include "save_game.h"
#include "error_codes.h"

static void draw_scores(resources res, SCORE_RANK_ELEM* gamers);
static int get_player_score(SAVE *restrict save_data, SCORE_RANK_ELEM *restrict player, bool reset_sig);
static int add_to_list(SCORE_RANK_ELEM *restrict rank_list, int short number_of_elements, SCORE_RANK_ELEM player);
static int shift_down_list(SCORE_RANK_ELEM *restrict rank_list, int index, int number_of_elements);

void best_score(resources res, SAVE* data){
    SCORE_RANK_ELEM gamers[10];
    load_save_game(save_file, &data);
    get_best_scores(data, gamers, 10);
    draw_scores(res, gamers);
    return;
}
static void draw_scores(resources res, SCORE_RANK_ELEM* gamers){
    while(!WindowShouldClose() && GetKeyPressed() != KEY_TAB){
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTextEx(res.vocaloid, "Best players' scores", (Vector2){(float)(1600 - MeasureText("Best players' scores", 56))/2,40.0}, 56, 2, WHITE);
        if(gamers->score == -1){
            DrawTextEx(res.vocaloid, "NO WINNERS HERE ):", (Vector2) {(float)(1600 - MeasureText("NO WINNERS HERE ):", 56))/2, (840 - 56)/2}, 56, 2, WHITE);
        }
        else{
            for(int i = 0; gamers[i].score != -1 && i < 10; i++){
                DrawTextEx(res.vocaloid, gamers[i].name, (Vector2){200, (float) (200 + 30*i)}, 40, 2, WHITE);
                DrawTextEx(res.vocaloid, TextFormat("%d", gamers[i].score), (Vector2){500, (float) (200 + 30*i)}, 40, 2, WHITE);
            }
        }
            EndDrawing();
    }
    return; 
}

int get_best_scores(SAVE *restrict save_data, SCORE_RANK_ELEM *restrict rank_list, int short number_of_elements)
{
    if(save_data == NULL) {return EINVAL;}
    if(save_data->list == NULL) {return EINVAL;}
    if(rank_list == NULL) {return EINVAL;}
    if(number_of_elements == 0) {return EINVAL;}

    int error_check = 0;
    for(int i = 0; i < number_of_elements; i++)
    {
        rank_list[i].score = -1;
    }

    if((size_t) number_of_elements > save_data->records_count) {number_of_elements = (short) save_data->records_count;}

    for(int i = 0; i < number_of_elements; i++)
    {
        SCORE_RANK_ELEM player = {"", 0};
        error_check = get_player_score(save_data, &player, 0);
        if(error_check != 0) {return error_check;}

        error_check = add_to_list(rank_list, number_of_elements, player);
        if(error_check != 0) {return error_check;}
    }

    get_player_score(NULL, NULL, 1);

    return 0;
}

static int shift_down_list(SCORE_RANK_ELEM *restrict rank_list, int index, int number_of_elements)
{
    if(rank_list == NULL) {return EINVAL;}
    if(index < 0) {return EINVAL;}
    if(number_of_elements == 0) {return EINVAL;}
    if(index >= number_of_elements) {return EINVAL;}

    for(int i = number_of_elements - 1; i > index; i--)
    {
        rank_list[i] = rank_list[i-1];
    }

    return 0;
}

static int add_to_list(SCORE_RANK_ELEM *restrict rank_list, int short number_of_elements, SCORE_RANK_ELEM player)
{
    if(rank_list == NULL) {return EINVAL;}
    if(number_of_elements == 0) {return EINVAL;}
    if (player.score == -1) {return EINVAL;}
    if(strcmp(player.name,"") == 0) {return EINVAL;}

    int error_check = 0;
    for(int i = 0; i < number_of_elements; i++)
    {
        if(rank_list[i].score < player.score) 
        {
            error_check = shift_down_list(rank_list, i, number_of_elements);
            if(error_check != 0) {return error_check;}
        
            rank_list[i].score = player.score;
            strncpy(rank_list[i].name, player.name, MAX_NAME_SIZE - 1);
            rank_list[i].name[MAX_NAME_SIZE - 1] = '\0';

            return 0;
        }
    }

    return 0;
}


static int get_player_score(SAVE *restrict save_data, SCORE_RANK_ELEM *restrict player, bool reset_sig)
{
    static RECORD_NODE *current_element = NULL;
    if(reset_sig) {current_element = NULL; return 0;}
    if(save_data == NULL) {return EINVAL;}
    if(player == NULL) {return EINVAL;}

    if(current_element == NULL)
    {
        current_element = save_data->list->head;
    } else 
    {
        current_element = current_element->next;
    }

    if(current_element == NULL)
    {
        return ENOENT;
    }

    player->score = (int) current_element->record->max_score;
    strncpy(player->name, current_element->record->player_name, MAX_NAME_SIZE - 1);
    player->name[MAX_NAME_SIZE - 1] = '\0';
    
    return 0;
}