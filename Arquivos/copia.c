#include <stdio.h>

int main(int argc, char ** argv)
{
    FILE *entrada, *saida;

    entrada = fopen(argv[1],"rb");

    if(!entrada)
    {
        printf("O arquivo de entrada nao foi possivel ser aberto.\n");
        return 1;
    }
    saida = fopen(argv[2],"wb");

    if(!saida)
    {
        printf("O arquivo de saida nao foi possivel ser aberto.\n");
        return 1;
    }

    int c = fgetc(entrada);

    while(c != EOF)
    {
        fputc(c,saida);
        c = fgetc(entrada);
    }

    fclose(entrada);
    fclose(saida);

    return 0;
}