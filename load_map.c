#include "load_map.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "./error_codes.h"

// Definições (dever ser movidas para um header proprio futuramente)

#define MAX_ROWS 20
#define MAX_COLUMNS 40

/*
// Assinaturas das Funções fornecidas

int load_map(char *restrict filename, char **restrict buffer);
int unload_map(char **restrict buffer);
int read_filename(char *restrict filename);
*/

// Assinatura das funções internas

static int check_filename(char *restrict filename); //Retorna 0 caso sucesso ou o codigo do erro.
static int open_file(char *filename, FILE** file); //Retorna 0 caso sucesso ou o codigo do erro. O endereço para receber o ponteiro para a stream deve vir em file
static int map_buffer_alloc(size_t rows, char ** restrict buffer, size_t columns); //Aloca memoria do buffer para o mapa
static int read_file_to_buffer(FILE *file, size_t rows, char *restrict buffer, size_t columns); // Le o mapa do arquivo para o buffer
static int map_buffer_dealloc(char **restrict buffer); //Desaloca memoria do mapa

/* Descontinuadas
//Foi usada em debug nas primeiras versões
static int print_buffer(size_t rows, const char *restrict buffer, size_t columns); //Imprime o mapa no terminal para provar que leu corretamente
*/

//Implementações das funções fornecidas

int load_map(char *restrict filename, char **restrict buffer)
{
  int error_check = 0;
  FILE *file = NULL;
  *buffer = NULL;

  error_check = check_filename(filename);
  if(error_check != 0) 
  {
    error_print(error_check);
    goto cleanup;
  }

  error_check = open_file(filename, &file);
  if(error_check != 0) 
  {
    error_print(error_check);
    goto cleanup;
  }

  error_check = map_buffer_alloc(MAX_ROWS, buffer, MAX_COLUMNS);
  if(error_check != 0) 
  {
    error_print(error_check);
    goto cleanup;
  }

  error_check = read_file_to_buffer(file, MAX_ROWS, *buffer, MAX_COLUMNS);
  if(error_check != 0) 
  {
    error_print(error_check);
    goto cleanup;
  }
  
  cleanup:
  if(error_check != 0){unload_map(buffer);}
  if(file != NULL) {fclose(file); file = NULL;}

  return error_check; 
}

int read_filename(char *restrict filename)
{
    if(fgets(filename,FILENAME_MAX,stdin) == NULL) {return EIO;}
    filename[strcspn(filename, "\n")] = 0;
    return 0;
}

int unload_map(char **restrict buffer)
{
    int error_check = 0;
    error_check = map_buffer_dealloc(buffer);
    if(error_check != 0) {error_print(error_check); return error_check;}
    return 0;
}

//Implementações das funções internas

static int open_file(char *filename, FILE** file)
{
    *file = fopen(filename, "r");
    if(*file == NULL) {return ENOENT;}
    return 0;
}

static int map_buffer_alloc(size_t const rows, char **restrict buffer, size_t const columns)
{
    *buffer = malloc(rows * columns * sizeof(char));
    if(*buffer == NULL) {return ENOMEM;}
    return 0;
}

static int map_buffer_dealloc(char **restrict buffer)
{
    if(*buffer == NULL) {return 0;}
    free(*buffer);
    *buffer = NULL;
    return 0;
}

static int read_file_to_buffer(FILE *file, size_t const rows, char *restrict buffer, size_t const columns)
{
    int readed_char = 0;
    for(unsigned int i = 0; i < rows; i++)
    {
        for(unsigned int j = 0; j < columns; j++)
        {
            readed_char = fgetc(file);
            if(readed_char == EOF || readed_char == '\n') {return EFILEFORM;}
            *(buffer + i * columns + j) = (char) readed_char;
        }
        readed_char = fgetc(file);
        if(readed_char != '\n' && readed_char != EOF) {return EFILEFORM;}
    }
    return 0;
}

static int check_filename(char *restrict filename)
{
    if(filename == NULL) {return EINVAL;}
    if(strlen(filename) > FILENAME_MAX) {return ENAMETOOLONG;}
    return 0;
}

/* Descontinuadas
//Foi usada em debug nas primeiras versões
static int print_buffer(const size_t rows, const char *restrict buffer, const size_t columns)
{
    for(unsigned int i = 0; i < rows; i++)
    {
        for(unsigned int j = 0; j < columns; j++)
        {
            printf("%c", *(buffer + i * columns + j));
        }
        printf("\n");
    }
    return 0;
}

*/