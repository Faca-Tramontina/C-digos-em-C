#include <stdio.h>

int main(int argc, char** argv)
{
    FILE *arquivo;
    int c;
    int linhas = 1;//o arquivo sempre começa com uma linha, que não possui o '\n'

    if(argc != 2)
    {
        fprintf(stderr, "Erro na chamada do comando.\n");
        fprintf(stderr, "Uso: %s [ARQUIVO]", argv[0]);
        return 1;
    }

    arquivo = fopen(argv[1],"rb");
    
    if(!arquivo)
    {
        fprintf(stderr, "Arquivo %s nao pode ser aberto para leitura.",argv[1]);
        return 1;
    }

    //-------------------- Leitura byte por byte --------------------//
    c = fgetc(arquivo);

    while(c != EOF)
    {
        char caracter = c;//converte c para um caracter

        if(caracter == '\n')//para cada '\n', o contador linhas será incrementado
        {
            linhas++;
        }
        printf("%c", c);
        c = fgetc(arquivo);
    }

    printf("\nQuantidade de linhas no arquivo: %d\n", linhas);

    fclose(arquivo);

}