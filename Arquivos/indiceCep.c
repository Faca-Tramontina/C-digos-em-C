#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _Indice_CEP
{
    char cep[8];
    long pos;  
};

struct _Endereco
{
	char logradouro[72];
	char bairro[72];
	char cidade[72];
	char uf[72];
	char sigla[2];
	char cep[8];
	char lixo[2];
};

typedef struct _Indice_CEP IndiceCEP;
typedef struct _Endereco Endereco;

int compara(const void *i1, const void *i2)//função que será usada para comparar por cep em qsort
{
    return strncmp(((IndiceCEP*)i1)->cep,((IndiceCEP*)i2)->cep,8);//ordenado em ordem crescente, para decrescente é só inverter o sinal da subtração
}

int main(int argc, char **argv)
{
    FILE *entrada;//arquivo cep.dat
    FILE *saida;//arquivo a ser criado/alterado indiceCep.dat
    long posicao;
    long n;
    Endereco endereco;
    IndiceCEP *indices;//ponteiro para espaço de memória para as estruturas IndiceCEP

    entrada = fopen("cep.dat","rb");
    saida = fopen("indiceCep.dat","wb");

    if(!entrada)
    {
        fprintf(stderr,"Erro ao abrir o arquivo de cep.\n");
    }
    if(!saida)
    {
        fprintf(stderr, "Erro ao abrir ou criar o arquivo de indices de cep.\n");
    }
    
    fseek(entrada, 0, SEEK_END);//posiciona a cabeça de leitura para o final do arquivo

    posicao = ftell(entrada);//baseado na posição final do arquivo, obtem-se o tamanho do arquivo

    n = posicao/sizeof(Endereco);//quantidade de registros no arquivo

    rewind(entrada);//posiciona a cabeça de leitura para o início do arquivo

    indices = (IndiceCEP*)malloc(n*sizeof(IndiceCEP));//aloca memória para os novos registros de indice 

    //-----------------Leitura Sequencial -------------------//
    int qnt = fread(&endereco,sizeof(Endereco),1,entrada);
    int i = 0;
    while(qnt > 0)
    {
        strncpy(indices[i].cep,endereco.cep,8); // indices[i].cep = endereco.cep (string)
        indices[i].pos = i;
        i++;
        qnt = fread(&endereco,sizeof(Endereco),1,entrada);
    }
    //------------------------------------------------------//

    qsort(indices,n,sizeof(IndiceCEP),compara);//ordena os registros IndiceCEP por CEP de forma lexicográfica

    fwrite(indices,sizeof(IndiceCEP),n,saida);//escreve todos os indices para a saida(cep.dat)

    fclose(entrada);
    fclose(saida);


    return 0;
}