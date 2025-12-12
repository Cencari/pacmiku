#ifndef SAVE_H
#define SAVE_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "error_codes.h"

//Macros
#define MAX_NAME_SIZE 64

//Tipos de Dados compostos
struct record_data
{
    char player_name[MAX_NAME_SIZE];
    
    unsigned int plays_count;
    unsigned int wins_count;

    int max_score;
    int mean_score;

    unsigned char life_count;

    unsigned int last_map;
};

struct record_node
{
    struct record_data *record;
    struct record_node *next;
    struct record_node *prev;
};

struct record_list
{
    struct record_node *head;
    struct record_node *tail;
};

struct save
{
    size_t records_count;
    struct record_list *list;
};

typedef struct record_data RECORD; //Os dados de um save
typedef struct record_node RECORD_NODE; //Um no da lista com um ponteiro para um RECORD_DATA e dois RECORD_LIST_NODE
typedef struct record_list RECORD_LIST; //Contem um ponteiro para o primeiro e para o ultimo elemento da lista de RECORD_LIST_NODE
typedef struct save SAVE; //Contem um ponteiro para um RECORD_LIST e o numero de elementos da lista

//Funcoes

int load_save_game(const char *restrict filename, SAVE **restrict save_data);
int unload_save_game(const char *restrict filename, SAVE **restrict save_data);
int update_save(const char *restrict filename, SAVE *restrict save_data, RECORD update);
int name_exist(RECORD_NODE *head, const char *restrict player_name, bool *restrict exists);
int retrive_data(SAVE *restrict save_data, const char *restrict player_name, RECORD *restrict record);
int create_record(RECORD **restrict record, const char *restrict player_name);

#endif
#undef WIDTH
#undef HEIGHT
