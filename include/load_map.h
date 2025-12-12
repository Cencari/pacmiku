#ifndef LOADER_H
#define LOADER_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <raylib.h>

#include "./error_codes.h"

#define MAX_ROWS 20
#define MAX_COLUMNS 40
#define WINDOW_WIDTH 1600
#define MAX_FILEPATH_SIZE 1024

int read_filename(char *restrict filename);
int load_map(const char *restrict filename, char **restrict buffer);
int unload_map(char **restrict buffer);
int check_filename(const char *restrict filename);  //Retorna 0 caso sucesso ou o codigo do erro.
int directory_manager(char** map_buffer_ptr, char* map_path);                   //Função que maneja a escolha do mapa nos diretórios

#endif
