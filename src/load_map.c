#include "load_map.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <raylib.h>

#include "error_codes.h"

/*
// Assinaturas das Funções fornecidas

int load_map(char *restrict filename, char **restrict buffer);
int unload_map(char **restrict buffer);
int read_filename(char *restrict filename);
int check_filename(char *restrict filename);
*/

// Assinatura das funções internas


static int open_file(const char *filename, FILE** file); //Retorna 0 caso sucesso ou o codigo do erro. O endereço para receber o ponteiro para a stream deve vir em file
static int map_buffer_alloc(size_t rows, char ** restrict buffer, size_t columns); //Aloca memoria do buffer para o mapa
static int read_file_to_buffer(FILE *file, size_t rows, char *restrict buffer, size_t columns); // Le o mapa do arquivo para o buffer
static int map_buffer_dealloc(char **restrict buffer); //Desaloca memoria do mapa

/* Descontinuadas
//Foi usada em debug nas primeiras versões
static int print_buffer(size_t rows, const char *restrict buffer, size_t columns); //Imprime o mapa no terminal para provar que leu corretamente
*/

//Implementações das funções fornecidas

int load_map(const char *restrict filename, char **restrict buffer)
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

static int open_file(const char *filename, FILE** file)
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
            if(readed_char == EOF || ((char)readed_char) == '\n') {return EFILEFORM;}
            *(buffer + i * columns + j) = (char) readed_char;
        }
        readed_char = fgetc(file);
        if (((char)readed_char) == '\r') {readed_char = fgetc(file);}
        if(((char)readed_char) != '\n' && readed_char != EOF) {return EFILEFORM;}
    }
    return 0;
}

int check_filename(const char *restrict filename)
{
    if(filename == NULL) {return EINVAL;}
    if(strlen(filename) > FILENAME_MAX) {return ENAMETOOLONG;}
    return 0;
}

int directory_manager(char** map_buffer_ptr, char* map_path){ 
    char directory[MAX_FILEPATH_SIZE] = { 0 };
    strcpy(directory, GetWorkingDirectory());
    
    if (directory[strlen(directory) - 1] != '/' && directory[strlen(directory) - 1] != '\\') {
        strcat(directory, "/maps");
    } else {
        strcat(directory, "maps");
    }

    if (!DirectoryExists(directory)) return -1; 

    FilePathList files = LoadDirectoryFiles(directory);

    int btnBackPressed = false;

    while (!WindowShouldClose())
    {

        if (btnBackPressed)
        {
            strcpy(directory, GetPrevDirectoryPath(directory));
            UnloadDirectoryFiles(files);
            files = LoadDirectoryFiles(directory);
            btnBackPressed = false;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            DrawText(directory, 100, 40, 20, DARKGRAY);

            DrawRectangle(40.0f, 38.0f, 48, 24, BLACK);
            DrawText("BACK", 45, 42, 10, RAYWHITE);
            
            if(CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 40.0f, 38.0f, 48, 24 })){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    btnBackPressed = true;
                }
            }

            for (int i = 0; i < (int)files.count; i++)
            {
                const char* fileName = GetFileName(files.paths[i]);
                
                if (fileName[0] == '.') continue;

                float yPos = 100.0f + 40.0f * i;
                Rectangle itemRect = {0.0f, yPos, (float)WINDOW_WIDTH, 35.0f};
                
                bool isFile = IsPathFile(files.paths[i]);
                Color itemColor = isFile ? LIGHTGRAY : BEIGE;

                DrawRectangleRec(itemRect, itemColor);
                DrawText(fileName, 20, yPos + 10, 20, DARKGRAY);

                if(CheckCollisionPointRec(GetMousePosition(), itemRect)){

                    DrawRectangleLinesEx(itemRect, 2, RED);

                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        if(isFile){
                            char fullPath[MAX_FILEPATH_SIZE];
                            strcpy(fullPath, files.paths[i]);

                            if(!check_filename(fullPath)){

                                int result = load_map(fullPath, map_buffer_ptr);
                                strcpy(map_path, fullPath);
                                UnloadDirectoryFiles(files); 
                                return result;
                            }
                        }
                        else{
                            strcpy(directory, files.paths[i]);
                            UnloadDirectoryFiles(files);
                            files = LoadDirectoryFiles(directory);
                            break;
                        }
                    }
                }
            }
        EndDrawing();
    }
    UnloadDirectoryFiles(files);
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
