#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 20
#define MAX_COLUMNS 40
#define EFILEFORM 144 //Invalid File Format

// Bibliotecas para a futura melhoria do codigo
#include <errno.h>
#include <limits.h>
#include <string.h>

int read_filename(char *restrict filename);
int open_file(char *filename, FILE** file); //Retorna 0 caso sucesso ou o codigo do erro. O endereço para receber o ponteiro para a stream deve vir em file
int map_buffer_alloc(size_t rows, char ** restrict buffer, size_t columns); //Aloca memoria do buffer para o mapa
int read_file_to_buffer(FILE *file, size_t rows, char *restrict buffer, size_t columns); // Le o mapa do arquivo para o buffer
int map_buffer_dealloc(char **restrict buffer); //Desaloca memoria do mapa
int print_buffer(size_t rows, const char *restrict buffer, size_t columns); //Imprime o mapa no terminal para provar que leu corretamente
void error_print(int error_code); //Imprime uma mensagem de erro em stderr e aborta o programa


int main()
{
  int error_check = 0;
  FILE *file = NULL;
  char *buffer = NULL;
  char filename[FILENAME_MAX];

  error_check = read_filename(filename);
  if(error_check != 0) {error_print(error_check);}

  error_check = open_file(filename, &file);
  if(error_check != 0) {error_print(error_check);}

  error_check = map_buffer_alloc(MAX_ROWS, &buffer, MAX_COLUMNS);
  if(error_check != 0) {error_print(error_check);}

  error_check = read_file_to_buffer(file, MAX_ROWS, buffer, MAX_COLUMNS);
  if(error_check != 0) {error_print(error_check);}

  error_check = print_buffer(MAX_ROWS, buffer, MAX_COLUMNS);
  if(error_check != 0) {error_print(error_check);}

  error_check = map_buffer_dealloc(&buffer);
  if(error_check != 0) {error_print(error_check);}
  
  fclose(file);
  file = NULL;


  return 0; 
}

int open_file(char *filename, FILE** file)
{
    *file = fopen(filename, "r");
    if(*file == NULL) {return ENOENT;}
    return 0;
}

int map_buffer_alloc(size_t const rows, char **restrict buffer, size_t const columns)
{
    *buffer = malloc(rows * columns * sizeof(char));
    if(*buffer == NULL) {return ENOMEM;}
    return 0;
}

int map_buffer_dealloc(char **restrict buffer)
{
    free(*buffer);
    *buffer = NULL;
    return 0;
}

int read_file_to_buffer(FILE *file, size_t const rows, char *restrict buffer, size_t const columns)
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

int print_buffer(const size_t rows, const char *restrict buffer, const size_t columns)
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

void error_print(int error_code)
{
    switch(error_code)
    {
        case ENOENT:
            fprintf(stderr, "Arquivo nao encontrado\n");
            break;
        case ENOMEM:
            fprintf(stderr, "Memoria insuficiente\n");
            break;
        case EFILEFORM:
            fprintf(stderr, "Formato do arquivo invalido\n");
            break;
        case EIO:
            fprintf(stderr, "Erro de E/S\n");
            break;        
        default:
            fprintf(stderr, "Erro desconhecido\n");
            break;
    }
    exit(EXIT_FAILURE);
}


int read_filename(char *restrict filename)
{
    if(fgets(filename,FILENAME_MAX,stdin) == NULL) {return EIO;}
    filename[strcspn(filename, "\n")] = 0;
    return 0;
}
