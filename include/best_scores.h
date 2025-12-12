#ifndef BEST_SCORES_H
#define BEST_SCORES_H

#include "defines.h"
#include "save_game.h"
#include "utils.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840

struct score_list
{
  char name[MAX_NAME_SIZE];
  int score;
};
typedef struct score_list SCORE_RANK_ELEM;

void best_score(resources res);
int get_best_scores(SAVE *restrict save_data, SCORE_RANK_ELEM *restrict rank_list, int short number_of_elements);

#endif
