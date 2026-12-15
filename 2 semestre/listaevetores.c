#include <stdio.h>
#include <string.h>
#define MaxItens 10 // quantidade maxima de itens na lista
#define TamItem 20 // espaco de cada item, incluindo o terminador
typedef char tipodeLista[MaxItens][TamItem]; // vetor de strings definida por capacidade maxima fixa

// Inicializa todas as posicoes como vazias.
void criaLista(tipodeLista Lista)
{
    int i;
    for (i = 0; i < MaxItens; i++)
        Lista[i][0] = '\0';
}
// Conta os itens ocupados antes da primeira posicao vazia.
int contaLista(tipodeLista Lista)
    {
        int i;
        for (i = 0; i < MaxItens && strlen(Lista[i]) > 0; i++)
            ;
        return (i);
    }
// Mostra os itens ocupados da lista.
void imprimeLista(tipodeLista Lista)
{
    int i;
    printf("\nItens da lista de compras\n");
    for (i = 0; i < MaxItens && strlen(Lista[i]) > 0; i++)
        printf("\n%s", Lista[i]);
}
void insereLista(tipodeLista Lista, char *item)
{
    int i;
    // Procura a primeira posicao vazia para inserir o item.
    for (i = 0; i < MaxItens && strlen(Lista[i]) > 0; i++)
        ;
    if (i < MaxItens)
        strcpy(Lista[i], item);
    else
        printf("Lista cheia, nao pode inserir");
}
void retiraLista(tipodeLista Lista, char *item)
{
    int i;
    // Procura o item; se encontrar, desloca os seguintes para preencher o espaco.
    for (i = 0; i < MaxItens && strlen(Lista[i]) > 0 &&
                (strcmp(Lista[i], item) != 0);
        i++)
        ;
    if (i < MaxItens && (strcmp(Lista[i], item) == 0))
    {
        printf("\nItem (%s) encontrado, removendo", item);
        if (i < (MaxItens - 1))
        {
            for (; i < (MaxItens - 1) && strlen(Lista[i]) > 0; i++)
                strcpy(Lista[i], Lista[i + 1]);
        }
        Lista[MaxItens - 1][0] = '\0';
    }
    else
        printf("\nItem (%s) nao encontrado", item);
}
int main()
{
    tipodeLista Lista;
    
    int opcao;
    int contador;
    char item[TamItem];
    char buffer[10];

    criaLista(Lista); // Prepara a lista vazia antes de exibir o menu.
    opcao = 0;
    // Repete o menu ate o usuario escolher a opcao 5.
    while (opcao != 5)
    {
        printf("\nLista de Strings com alocacao");
        printf("\n1- Inseri item na lista");
        printf("\n2- Retira item na lista");
        printf("\n3- Contar item na lista");
        printf("\n4- Imprime item na lista");
        printf("\n5- Encerrar!");

        printf("\nOpcao: ");

        fgets(buffer, 10, stdin);
        if (sscanf(buffer, "%d", &opcao) != 1)
        {
            printf("\nOpcao invalida!");
            continue;
        }
        switch (opcao)
        {
        case 1: // Le um item e adiciona na lista.

            printf("\nEntre com o item a inserir : ");
            fgets(item, TamItem, stdin);
            item[strcspn(item, "\n")] = '\0';
            insereLista(Lista, item);
            break;

        case 2: // Le um item e tenta remove-lo da lista.
            printf("\nEntre com o item a retirar : ");
            fgets(item, TamItem, stdin);
            item[strcspn(item, "\n")] = '\0';
            retiraLista(Lista, item);
            break;
        case 3: // Informa quantos itens estao cadastrados.
            contador = contaLista(Lista);
            printf("\nTamanho da lista: %d", contador);
            break;
        case 4: // Exibe os itens cadastrados.
            imprimeLista(Lista);
            break;
        case 5: // Encerra o laco do menu.
            printf("\nPrograma encerrado!");
            break;
        case 0:
            printf("\nUse a opcao 5 para encerrar.");
            break;

        default:
            printf("\nOpcao invalida!");
            break;
        }
    }

    return 0;
}
