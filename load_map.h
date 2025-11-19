#ifndef LOADER_H
#define LOADER_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "./error_codes.h"

int read_filename(char *restrict filename);
int load_map(char *restrict filename, char **restrict buffer);
int unload_map(char **restrict buffer);

#endif