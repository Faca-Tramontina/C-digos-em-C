#include <stdio.h>
int main(int argc, char** argv)
{
    FILE *arquivo;
    int c;
    int ocorrencias[256] = {0};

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


    //---------------- Leitura byte por byte ----------------//
    c = fgetc(arquivo);

    while(c != EOF)
    {
        char caracter = c;//converte o inteiro para caracter

        ocorrencias[c]++;//registra a quantidade de ocorrências de cada byte

        printf("%c", c);

        c = fgetc(arquivo);
    }

    puts("");

    for(int i = 0; i < 256; i++)
    {
        if((i >= 65 && i <= 90) || (i >= 97 && i<=122)) //esse intervalo corresponde as letras maiúsculas e minúsculas, de acordo com a tabela ASCII
        {
            printf("%c = %d\n", i,ocorrencias[i]);
        }
    }

    fclose(arquivo);

}