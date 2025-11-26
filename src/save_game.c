#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>

#include "error_codes.h"
#include "load_map.h"
#include "save_game.h"


/* As assinaturas das funcoes que o header fornece

int load_save_game(char *restrict filename, SAVE **restrict save_data);
int unload_save_game(SAVE **restrict save_data);

*/

// As assinaturas das Funcoes para load do save para memoria
static int test_save(const char *restrict filename); //Verifica se o arquivo de save existe, se não existir cria ele com a marcação de 0 valores
static int open_file(const char *restrict filename, FILE** file);
static int retrieve_save_size(FILE *restrict save_file, size_t *restrict size); //Pega a marcaçao da quantidade de valores no save
static int save_memory_alloc(SAVE **restrict save_data);
static int record_node_memory_alloc(RECORD_LIST *restrict list, size_t size);
static int record_list_memory_alloc(RECORD_LIST **restrict list, size_t size);
static int load_record_list(FILE *restrict save_file, RECORD_LIST list, size_t size);
static int load_save(FILE *restrict save_file, SAVE **restrict save_data, size_t save_size);
static int record_node_memory_dealloc(RECORD_LIST **restrict list);
static int record_list_memory_dealloc(RECORD_LIST **restrict list);
static int save_memory_dealloc(SAVE **restrict save_data);
static int unload_save(SAVE **restrict save_data);
static int dump_save_to_disk(const char *restrict filename, SAVE save_data);

// As assinaturas das Funcoes para modificar save
static int open_append_file(const char *restrict filename, FILE** file);
static int add_element_save_file(const char *restrict filename, const size_t *restrict save_size, RECORD data);
static int add_element_save_data(SAVE *restrict save_data, RECORD data);
static int add_element_save(const char *restrict filename, SAVE *restrict save_data, RECORD data);
static int name_exist(RECORD_NODE *head, const char *restrict player_name, bool *restrict exists);
static int update_save_record(RECORD_LIST list, const char *restrict player_name, RECORD update);

// Implementacao das Funcoes para load do save para memoria
int load_save_game(const char *restrict filename, SAVE **restrict save_data)
{
    int error_check = 0;
    FILE *save_file = NULL;

    *save_data = NULL;

    size_t save_size = 0;

    error_check = check_filename(filename);
    if(error_check != 0) {error_print(error_check); goto cleanup;}

    error_check = test_save(filename);
    if(error_check != 0) {error_print(error_check); goto cleanup;}

    error_check = open_file(filename, &save_file);
    if(error_check != 0) {error_print(error_check); goto cleanup;}

    error_check = retrieve_save_size(save_file, &save_size);
    if(error_check != 0) {error_print(error_check); goto cleanup;}

    error_check = load_save(save_file, save_data, save_size);
    if(error_check != 0) {error_print(error_check); goto cleanup;}



    cleanup:
    if(save_file != NULL) {fclose(save_file); save_file = NULL;}
    if(error_check != 0) {unload_save(save_data);}
    return error_check;
}

int unload_save_game(const char *restrict filename, SAVE **restrict save_data)
{
    if(save_data == NULL) {return EINVAL;}
    if(*save_data == NULL) {return 0;}
    
    int error_check = 0;

    error_check = dump_save_to_disk(filename, **save_data);
    if(error_check != 0) {return error_check;}

    error_check = unload_save(save_data);
    if(error_check != 0) {return error_check;}

    return 0;
}

static int test_save(const char *restrict filename)
{
    if(filename == NULL) {return EINVAL;}

    size_t sucessful_read = false;
    size_t read_value = 0;
    FILE * save_stream = fopen(filename, "rb");
    if(save_stream != NULL)
    {
        sucessful_read = fread(&read_value, sizeof(size_t), 1, save_stream);
        if(!sucessful_read) {fclose(save_stream); return EFILEFORM;}
        fclose(save_stream);
        return 0;
    }

    save_stream = fopen(filename, "wb");
    if(save_stream == NULL) {return EIO;}

    fwrite(&read_value, sizeof(size_t), 1, save_stream);
    fflush(save_stream);

    fclose(save_stream);
    return 0;
}

static int open_file(const char *restrict filename, FILE** file)
{
    if(filename == NULL) {return EINVAL;}
    if(file == NULL) {return EINVAL;}

    *file = fopen(filename, "rb");
    if(*file == NULL) {return ENOENT;}
    return 0;
}

static int retrieve_save_size(FILE *restrict save_file, size_t *restrict size)
{
    if(save_file == NULL){return EINVAL;}
    if(size == NULL) {return EINVAL;}

    size_t cont = 0;
    cont = fread(size, sizeof(size_t), 1, save_file);

    if(cont != 1){return EIO;}
    return 0;
}

static int save_memory_alloc(SAVE **restrict save_data)
{
    if(save_data == NULL) {return EINVAL;}

    *save_data = malloc(sizeof(SAVE));
    if(*save_data == NULL) {return ENOMEM;}
    (*save_data)->list = NULL;
    (*save_data)->records_count = 0;

    return 0;
}

static int record_node_memory_alloc(RECORD_LIST *restrict list, size_t size)
{
    if(list == NULL) {return EINVAL;}
    if(size == 0) {return EINVAL;}

    RECORD_NODE *record_node = NULL;
    record_node = (RECORD_NODE*) malloc(sizeof(RECORD_NODE));
    if(record_node == NULL) {return ENOMEM;}

    record_node->prev = NULL;
    record_node->next = NULL;
    record_node->record = NULL;

    list->head = record_node;

    record_node->record = malloc(sizeof(RECORD));
    if(record_node->record == NULL) {return ENOMEM;}


    for(size_t i = 1; i < size; i++)
    {
        record_node->next = (RECORD_NODE*) malloc(sizeof(RECORD_NODE));
        if(record_node->next == NULL) {return ENOMEM;}

        record_node->next->prev = record_node;
        record_node = record_node->next;
        record_node->next = NULL;

        record_node->record = (RECORD*) malloc(sizeof(RECORD));
        if(record_node->record == NULL) {return ENOMEM;}
    }

    record_node->next = NULL;
    list->tail = record_node;

    return 0;
}

static int record_list_memory_alloc(RECORD_LIST **restrict list, size_t size)
{
    int error_check = 0;

    if(list == NULL) {return EINVAL;}

    *list = malloc(sizeof(RECORD_LIST));
    if(*list == NULL) {return ENOMEM;}

    (*list)->head = NULL;
    (*list)->tail = NULL;

    if(size == 0) {return 0;}

    error_check = record_node_memory_alloc(*list, size);
    if(error_check != 0) {return error_check;}

    return 0;
}

static int load_record_list(FILE *restrict save_file, RECORD_LIST list, size_t size)
{
    if(save_file == NULL) {return EINVAL;}
    if(size == 0) {return EINVAL;}
    if(list.head == NULL) {return EINVAL;}

    RECORD_NODE* head = list.head;
    size_t cont = 0;

    for(size_t i = 0; i < size; i++)
    {
        cont = 0;
        cont = fread(head->record, sizeof(RECORD), 1, save_file);
        if(cont != 1) {return EIO;}

        head = head->next;
    }

    if(head != list.tail->next){return EINVAL;}
    return 0;
}

static int load_save(FILE *restrict save_file, SAVE **restrict save_data, size_t save_size)
{
    int error_check = 0;
    if(save_file == NULL){return EINVAL;}
    if(save_data == NULL) {return EINVAL;}

    error_check = save_memory_alloc(save_data);
    if(error_check != 0) {return error_check;}

    (*save_data)->records_count = save_size;
    error_check = record_list_memory_alloc(&(*save_data)->list, save_size);
    if(error_check != 0) {return error_check;}

    if(save_size == 0) {return 0;}

    error_check = load_record_list(save_file, *(*save_data)->list, save_size);
    if(error_check != 0) {return error_check;}

    return 0;
}

static int record_node_memory_dealloc(RECORD_LIST **restrict list)
{
    if(list == NULL) {return EINVAL;}
    if(*list == NULL) {return 0;}

    RECORD_NODE *head = (*list)->head;
    (*list)->head = NULL;
    
    RECORD_NODE *temp = NULL;

    while (head != NULL)
    {
        temp = head->next;
        if(head->record != NULL) {free(head->record);}
        free(head);
        head = temp;
    }
    
    (*list)->tail = NULL;

    return 0;
}

static int record_list_memory_dealloc(RECORD_LIST **restrict list)
{
    if(list == NULL) {return EINVAL;}
    if(*list == NULL) {return 0;}

    record_node_memory_dealloc(list);
    free(*list);
    *list = NULL;

    return 0;
}

static int save_memory_dealloc(SAVE **restrict save_data)
{
    if(save_data == NULL) {return EINVAL;}

    record_list_memory_dealloc(&(*save_data)->list);

    free(*save_data);
    *save_data = NULL;

    return 0;
}


static int unload_save(SAVE **restrict save_data)
{
    if(save_data == NULL) {return EINVAL;}
    if(*save_data == NULL) {return 0;}
    
    int error_check = 0;

    error_check = save_memory_dealloc(save_data);
    if(error_check != 0) {return error_check;}

    return 0;
}

static int dump_save_to_disk(const char *restrict filename, SAVE save_data)
{
    if(filename == NULL) {return EINVAL;}
    size_t write_check = 0;
    FILE *save_file = fopen(filename, "wb");
    if(save_file == NULL) {return ENOENT;}

    write_check = fwrite(&save_data.records_count, sizeof(size_t), 1, save_file);
    if(write_check != 1) {fclose(save_file); return EIO;}
    fflush(save_file);

    RECORD_NODE *head = save_data.list->head;

    for(size_t i = 0; i < save_data.records_count; i++)
    {
        write_check = fwrite(head->record, sizeof(RECORD), 1, save_file);
        if(write_check != 1) {fclose(save_file); return EIO;}
        head = head->next;
    }

    fclose(save_file);
    return 0;
}

// Implementacao das Funcoes para modificar save

static int open_append_file(const char *restrict filename, FILE** file)
{
    if(filename == NULL) {return EINVAL;}
    if(file == NULL) {return EINVAL;}

    *file = fopen(filename, "r+b");
    if(*file == NULL) {return ENOENT;}

    fseek(*file, 0, SEEK_END);
    return 0;
}

static int add_element_save_file(const char *restrict filename, const size_t *restrict save_size, RECORD data)
{
    int error_check = 0;
    size_t cont = 0;
    if(filename == NULL) {return EINVAL;}
    if(save_size == NULL) {return EINVAL;}

    FILE *file = NULL;
    error_check = open_append_file(filename, &file);
    if(error_check != 0){return error_check;}

    cont = fwrite(&data, sizeof(RECORD), 1, file);
    if(cont != 1) {fclose(file);return EIO;}

    rewind(file);

    cont = fwrite(save_size, sizeof(size_t), 1, file);
    if(cont != 1) {fclose(file);return EIO;}

    fclose(file);
    return 0;
}

static int add_element_save_data(SAVE *restrict save_data, RECORD data)
{
    if(save_data == NULL) {return EINVAL;}

    RECORD_NODE *tmp = (RECORD_NODE*) malloc(sizeof(RECORD_NODE));
    if(tmp == NULL) {return ENOMEM;}

    tmp->record = (RECORD*) malloc(sizeof(RECORD));
    if(tmp->record == NULL) {free(tmp);return ENOMEM;}

    *tmp->record = data;

    tmp->prev = save_data->list->tail;

    if(save_data->list->tail == NULL) { save_data->list->head = tmp; } else { save_data->list->tail->next = tmp; }

    save_data->list->tail = tmp;
    save_data->list->tail->next = NULL;

    (*save_data).records_count += 1;

    return 0;
}

static int add_element_save(const char *restrict filename, SAVE *restrict save_data, RECORD data)
{
    
    int error_check = 0;

    if(filename == NULL) {return EINVAL;}
    if(save_data == NULL) {return EINVAL;}

    error_check = add_element_save_data(save_data, data);
    if(error_check != 0) {return error_check;}

    error_check = add_element_save_file(filename, &(*save_data).records_count, data);
    if(error_check != 0) {return error_check;}

    return 0;
}

int create_record(RECORD **restrict record, const char *restrict player_name)
{
    if(record == NULL) {return EINVAL;}
    if(player_name == NULL) {return EINVAL;}

    *record = (RECORD*) calloc(1, sizeof(RECORD));
    if(*record == NULL) {return ENOMEM;}

    strncpy((*record)->player_name, player_name, MAX_NAME_SIZE - 1);
    (*record)->player_name[MAX_NAME_SIZE - 1] = '\0';
    return 0;
}

static int name_exist(RECORD_NODE *head, const char *restrict player_name, bool *restrict exists)
{
    if(player_name == NULL) {return EINVAL;}
    if(exists == NULL) {return EINVAL;}

    for(RECORD_NODE *tmp = head; tmp != NULL; tmp = tmp->next)
    {
        if(strcmp(tmp->record->player_name, player_name) == 0)
        {
            *exists = true;
            return 0;
        }
    }

    *exists = false;
    
    return 0;
}

static int update_save_record(RECORD_LIST list, const char *restrict player_name, RECORD update)
{
    if(player_name == NULL) {return EINVAL;}
    if(list.head == NULL) {return EINVAL;}

    RECORD_NODE *head = list.head;

    for(RECORD_NODE *tmp = head; tmp != NULL; tmp = tmp->next)
    {
        if(strcmp(tmp->record->player_name, player_name) == 0)
        {
            *tmp->record = update;
            return 0;
        }
    }

    return ENOENT;
}

int update_save(const char *restrict filename, SAVE *restrict save_data, RECORD update)
{
    int error_check = 0;
    bool exists = false;

    error_check = name_exist(save_data->list->head, update.player_name, &exists);
    if(error_check != 0) {return error_check;}

    if(!exists)
    {
        error_check = add_element_save(filename, save_data, update);
        if(error_check != 0) {return error_check;}
        
    } else 
    {
        error_check = update_save_record(*save_data->list, update.player_name, update);
        if(error_check != 0) {return error_check;}
    }

    return 0;
}

int retrive_data(SAVE *restrict save_data, const char *restrict player_name, RECORD *restrict record)
{
    if(save_data == NULL) {return EINVAL;}
    if(save_data->list == NULL) {return EINVAL;}
    if(player_name == NULL) {return EINVAL;}
    if(record == NULL) {return EINVAL;}

    int error_check = 0;
    bool exist = false;

    error_check = name_exist(save_data->list->head, player_name, &exist);
    if(error_check != 0) {return error_check;}

    if(!exist) 
    {
        memset(record, 0, sizeof(RECORD));
        return 0;
    }

    for(RECORD_NODE *tmp = save_data->list->head; tmp != NULL; tmp = tmp->next)
    {
        if(strcmp(tmp->record->player_name, player_name) == 0)
        {
            *record = *tmp->record;
            return 0;
        }
    }

    return EINVAL;
}
