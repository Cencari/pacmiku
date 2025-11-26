#ifndef LOADER_H
#define LOADER_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "./error_codes.h"

#define MAX_ROWS 20
#define MAX_COLUMNS 40

int read_filename(const char *restrict filename);
int load_map(const char *restrict filename, char **restrict buffer);
int unload_map(char **restrict buffer);
int check_filename(const char *restrict filename); //Retorna 0 caso sucesso ou o codigo do erro.

#endif
