#include <errno.h>
#include <stdio.h>
#include "./error_codes.h"
#include <raylib.h>

#define WIDTH_BUTTON 400
#define HEIGHT_BUTTON 500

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
        case EINVAL:
            fprintf(stderr, "Argumento invalido\n");
            break;
        case ENAMETOOLONG:
            fprintf(stderr, "Nome do arquivo muito longo\n");
            break;
        default:
            fprintf(stderr, "Erro desconhecido\n");
            break;
    }
}

void draw_error_print(int error_code){
    bool press_x = false;
    while (!WindowShouldClose() || press_x == true)
    {   Rectangle big = {(1600 - WIDTH_BUTTON )/2, (840 - HEIGHT_BUTTON)/2, WIDTH_BUTTON , HEIGHT_BUTTON};
        Rectangle small = {1600-WIDTH_BUTTON -40, (840-HEIGHT_BUTTON)/2, 40, 40};
        Vector2 position = (Vector2) {(1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2};
        Font FONT_DEFAULT = GetFontDefault();
        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangleRec(big, GRAY);
            DrawRectangleRec(small, BLUE);
            switch(error_code)
            {
                GetFontDefault();
                case ENOENT:
                    DrawTextEx(FONT_DEFAULT, "Arquivo nao encontrado", position, 12, 2, BLACK);
                    break;
                case ENOMEM:
                    DrawTextEx(FONT_DEFAULT, "Memoria insuficiente", position, 12, 2, BLACK);
                    break;
                case EFILEFORM:
                    DrawTextEx(FONT_DEFAULT, "Formato de arquivo invalido", position, 12, 2, BLACK);
                    break;
                case EIO:
                    DrawTextEx(FONT_DEFAULT, "Erro de E/S", position, 12, 2, BLACK);
                    break;
                case EINVAL:
                    DrawTextEx(FONT_DEFAULT, "Argumento invalido", position, 12, 2, BLACK);
                    break;
                case ENAMETOOLONG:
                    DrawTextEx(FONT_DEFAULT, "Nome do arquivo muito longo", position, 12, 2, BLACK);
                    break;
                default:
                    DrawTextEx(FONT_DEFAULT, "Erro desconhecido", position, 12, 2, BLACK);
                    break;
            }
        if(CheckCollisionPointRec(GetMousePosition(), small)){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                press_x = true;
            }
        }
        EndDrawing();
    }
}
