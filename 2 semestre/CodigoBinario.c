#include <stdio.h>
#include <stdbool.h>

#define TAM 10

int buscaSeq(int *vet, int tam, int valor)
{
    int i = 0;
    int pos = -1;
    while ((i < tam) && (pos == -1))
    {
        if (valor == vet[i])
            pos = i;
        i++;
    }
    return (pos);
}
int buscaBin(int *vet, int inicio, int fim, int valor)
{
    int meio;
    int pos = -1;
    int i, f;

    i = inicio;
    f = fim;

    while ((i <= f) && (pos == -1))
    {
        meio = (i + f) / 2;
        if (valor == vet[meio])
            pos = meio;
        else if (valor > vet[meio])
            i = meio + 1;
        else
            f = meio - 1;
    }
    return (pos);
}
int estaEmOrdemCrescente(int *vet, int tam)
{
    int i;
    for (i = 0; i < tam - 1; i++)
    {
        if (vet[i] > vet[i + 1])
            return 0;
    }
    return 1;
}

int main(void)
{
    int vet[TAM];
    int preenchido = 0;
    int opcao = -1;
    int valor, pos, i;

    while (opcao != 0)
    {
        printf("\n=== MENU ===\n");
        printf("1 - Informar 10 numeros inteiros\n");
        printf("2 - Buscar numero (Busca Sequencial)\n");
        printf("3 - Buscar numero (Busca Binaria)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1:
            printf("\nDigite os %d numeros inteiros:\n", TAM);
                for (i = 0; i < TAM; i++)
                {
                    printf("Posicao [%d]: ", i);
                    scanf("%d", &vet[i]);
                }
                preenchido = 1;
                printf("Numeros armazenados com sucesso!\n");
                break;

            case 2:
                if (preenchido == 0)
                {
                    printf("Primeiro informe os 10 numeros na opcao 1.\n");
                    break;
                }
                printf("Informe o numero a ser buscado: ");
                scanf("%d", &valor);

                pos = buscaSeq(vet, TAM, valor);
                if (pos != -1)
                    printf("Elemento encontrado na posicao: %d\n", pos);
                else
                    printf("Valor nao encontrado\n");
                break;

            case 3:
                if (preenchido == 0)
                {
                    printf("Primeiro informe os 10 numeros na opcao 1.\n");
                    break;
                }
                if (estaEmOrdemCrescente(vet, TAM) == 0)
                {
                    printf("Para realizar a busca binaria, os valores devem ter sido fornecidos em ordem crescente.\n");
                    break;
                }
                printf("Informe o numero a ser buscado: ");
                scanf("%d", &valor);

                pos = buscaBin(vet, 0, TAM - 1, valor);
                if (pos != -1)
                    printf("Elemento encontrado na posicao: %d\n", pos);
                else
                    printf("Valor nao encontrado\n");
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    }

    return 0;
}
