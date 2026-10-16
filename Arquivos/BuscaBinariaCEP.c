#include <stdio.h>
#include <string.h>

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

int main(int argc, char**argv)
{
	FILE *f;
	Endereco e;
	int qt;
	int c;

	if(argc != 2)
	{
		fprintf(stderr, "USO: %s [CEP]", argv[0]);
		return 1;
	}

	c = 0;
	printf("Tamanho da Estrutura: %ld\n\n", sizeof(Endereco));
	f = fopen("cep_ordenado.dat","rb");

	fseek(f,0,SEEK_END); //posiciona a cabeça de leitura para o final do arquivo

	long tamanhoBytes = ftell(f);//baseado na posição final do arquivo, obtem-se o tamanho do arquivo

	long tamanhoRegistros = tamanhoBytes/sizeof(Endereco);//quantidade de registros no arquivo

	//-------------------- Busca Binária --------------------//
	long inicio = 0;
	long fim = tamanhoRegistros-1;

	while(inicio <= fim)
	{
		c++;
		
		long meio = (inicio+fim)/2;
		fseek(f,meio*sizeof(Endereco),SEEK_SET);//reposiciona a cabeça de leitura para a posição meio
		fread(&e,sizeof(Endereco),1,f);//recupera/lê o registro contido nesta posição

		if(strncmp(argv[1],e.cep,8) == 0)
		{
			printf("%.72s\n%.72s\n%.72s\n%.72s\n%.2s\n%.8s\n",e.logradouro,e.bairro,e.cidade,e.uf,e.sigla,e.cep);
			break;
		}
		else if(strncmp(argv[1], e.cep,8) > 0)
		{
			inicio = meio + 1;
		}
		else
		{
			fim = meio - 1;
		}
	}
	printf("Total Lido: %d\n", c);
	fclose(f);
}
