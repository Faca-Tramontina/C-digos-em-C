#include <stdio.h>
#include <string.h>

/*Um programa que utiliza o arquivo de indices de cep para buscar o registro Endereço no arquivo cep.dat com o cep correspondente, com uso da busca binária para maior eficácia na busca.*/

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

int main(int argc, char **argv)
{
    FILE *arquivo;
    FILE *procura;
    IndiceCEP indice;
    Endereco e;

    if(argc != 2)
    {
        fprintf(stderr, "USO: %s [CEP]", argv[0]);
		return 1;
    }

    arquivo = fopen("indiceCep.dat","rb");
    procura = fopen("cep.dat","rb");


    if(!arquivo)
    {
        fprintf(stderr,"Erro ao abrir o arquivo.\n");
    }
    if(!procura)
    {
        fprintf(stderr,"Erro ao abrir o arquivo.\n");
    }

    fseek(arquivo,0,SEEK_END);
    long tamanho_arquivo = ftell(arquivo);
    long n = tamanho_arquivo / sizeof(IndiceCEP);
    rewind(arquivo);
    int inicio = 0;
    int fim = n - 1;
    int counter = 0;

    while(inicio <= fim)
    {
        counter++;
        int meio = (inicio + fim) / 2;
        fseek(arquivo,meio * sizeof(IndiceCEP),SEEK_SET);
        fread(&indice, sizeof(IndiceCEP), 1, arquivo);
        
        if(strncmp(indice.cep,argv[1],8) == 0)
        {
            fseek(procura,indice.pos*sizeof(Endereco),SEEK_SET);
            fread(&e,sizeof(Endereco),1,procura);
            printf("%.72s\n%.72s\n%.72s\n%.72s\n%.2s\n%.8s\n",e.logradouro,e.bairro,e.cidade,e.uf,e.sigla,e.cep);
			break;
        }
        else if(strncmp(indice.cep,argv[1],8) > 0 )
        {
            fim = meio - 1;
        }
        else
        {
            inicio = meio + 1;
        }
    }

    printf("Quantidade lida: %d\n", counter);
    
    fclose(arquivo);
    fclose(procura);

    return 0;
}