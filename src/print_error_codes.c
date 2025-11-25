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
        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangleRec(big, GRAY);
            DrawRectangleRec(small, BLUE);
            switch(error_code)
            {
                case ENOENT:
                    DrawText("Arquivo nao encontrado", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                case ENOMEM:
                    DrawText("Memoria insuficiente", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                case EFILEFORM:
                    DrawText("Formato de arquivo invalido", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                case EIO:
                    DrawText("Erro de E/S", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                case EINVAL:
                    DrawText("Argumento invalido", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                case ENAMETOOLONG:
                    DrawText("Nome do arquivo muito longo", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
                    break;
                default:
                    DrawText("Erro desconhecido", (1600 - WIDTH_BUTTON )/2 + 10, (840 - HEIGHT_BUTTON)/2, 12, BLACK);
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
