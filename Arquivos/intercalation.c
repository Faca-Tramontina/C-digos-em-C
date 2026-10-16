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
	char lixo[2];
};

int compara(const void *e1, const void *e2)
{
	return strncmp(((Endereco*)e1)->cep,((Endereco*)e2)->cep,8);
}

int main(int argc, char** argv)
{
	Endereco ex, ey;

    for(int i = 0; i < N - 1; i++)
    {
        FILE *x, *y, *saida;

        int a = i*2;
        int b = N + i;

        char nome1[128];
        char nome2[128];
        char nome_saida[128];


        sprintf(nome1,"b%d.dat",a);
        sprintf(nome2,"b%d.dat",a+1);
        sprintf(nome_saida,"b%d.dat",b);

        x = fopen(nome1,"rb");
	    y = fopen(nome2,"rb");

        fread(&ex,sizeof(Endereco),1,x);
	    fread(&ey,sizeof(Endereco),1,y);

        saida = fopen(nome_saida,"wb");

        while(!feof(x) && !feof(y))
	    {
            if(compara(&ex,&ey)<0) // ea < eb
            {
                fwrite(&ex,sizeof(Endereco),1,saida);
                fread(&ex,sizeof(Endereco),1,x);
            }
            else // ea >= eb
            {
                fwrite(&ey,sizeof(Endereco),1,saida);
                fread(&ey,sizeof(Endereco),1,y);
            }
	    }

        while(!feof(x))
        {
            fwrite(&ex,sizeof(Endereco),1,saida);
            fread(&ex,sizeof(Endereco),1,x);		
        }
        
        while(!feof(y))
        {
            fwrite(&ey,sizeof(Endereco),1,saida);
            fread(&ey,sizeof(Endereco),1,y);		
        }

        fclose(x);
	    fclose(y);
	    fclose(saida);
    }
    return 0;
}

