#ifndef BEST_SCORES_H
#define BEST_SCORES_H

#include "play.h"
#include "save_game.h"
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 840
#define save_file "data/save"

struct score_element
{
  char name[MAX_NAME_SIZE];
  int score;
};

typedef struct score_element SCORE_RANK_ELEM;

void best_score(resources res, SAVE* data);
int get_best_scores(SAVE *restrict save_data, SCORE_RANK_ELEM *restrict rank_list, int short number_of_elements);

#endif
