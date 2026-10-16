#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 8

typedef struct _Endereco Endereco;

struct _Endereco
{
	char logradouro[72];
	char bairro[72];
	char cidade[72];
	char uf[72];
	char sigla[2];
	char cep[8];
	char lixo[2]; // Ao Espaço no final da linha + quebra de linha
};

int compara(const void *e1, const void *e2)
{
    return strncmp(((Endereco*)e1)->cep,((Endereco*)e2)->cep,8);
}

int main(void)
{
    FILE *arquivo = fopen("cep.dat","rb");

    if(!arquivo)
    {
        fprintf(stderr,"Nao foi possivel abrir o arquivo cep.dat.\n");
    }

    fseek(arquivo,0,SEEK_END);
    long tamanhoBytes = ftell(arquivo);
    long qtdRegistros = tamanhoBytes/ sizeof(Endereco);
    printf("Quantidade de registros: %d\n",qtdRegistros);
    long tamanhoBloco = qtdRegistros/N;
    long resto =  qtdRegistros%N;
    rewind(arquivo);
    Endereco* buffer = (Endereco*) malloc(sizeof(Endereco)*(tamanhoBloco+1));
    
    for(int i = 0; i < N; i++)
    {
        int qtd = tamanhoBloco+(i<resto?1:0);

        fread(buffer,sizeof(Endereco),qtd,arquivo);
        qsort(buffer,qtd,sizeof(Endereco),compara);

        char nome[128];
        sprintf(nome,"b%d.dat",i);

        FILE *f = fopen(nome,"wb");

        fwrite(buffer,sizeof(Endereco),qtd,f);

        fclose(f);
    }

    fclose(arquivo);
    free(buffer);

    return 0;
}