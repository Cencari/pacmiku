#include <stdio.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include "utils.h"

#define LOG_FILE "erro.log"

static int open_append_file(const char *restrict filename, FILE** file);


static int open_append_file(const char *restrict filename, FILE** file)
{
    if(filename == NULL) {return EINVAL;}
    if(file == NULL) {return EINVAL;}

    *file = fopen(filename, "a");
    if(*file == NULL) {return EACCES;}
    return 0;
}

int log_error(const int error_code, const char* message)
{
    FILE *file = NULL;

    int error_check = 0;

    error_check = open_append_file(LOG_FILE, &file);
    if(error_check != 0) {return error_check;}

    time_t tempo = 0;

    time(&tempo);

    if(fprintf(file, "[%s]: %s\t\t(%d)  \n\t * %s\n", ctime(&tempo), strerror(error_code), error_code, message) < 0) {fclose(file);return EIO;}

    fclose(file);
    
    return 0;
}

    





  
