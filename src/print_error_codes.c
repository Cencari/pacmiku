#include <errno.h>
#include <stdio.h>
#include "./error_codes.h"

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
