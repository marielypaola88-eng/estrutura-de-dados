#include <stdio.h>  // Biblioteca para entrada e saída: printf, fgets e sscanf.
#include <string.h> // Biblioteca para manipulação de strings.
#define MaxItens 10 // #define cria uma constante para a capacidade da lista.
#define TamItem 20  // Define o tamanho máximo de cada item.

typedef char Lista[MaxItens][TamItem]; // typedef cria um novo nome para um tipo.

Lista L1; // Declara uma lista global.

void criaLista(Lista l) // void indica que a função não retorna valor.
{
    for (int i = 0; i < MaxItens; i++) // for repete o comando para cada posição.
    {
        l[i][0] = '\0';
    }
}
void leString(char *texto, int tamanho) // char * representa um endereço de texto.
{
    fgets(texto, tamanho, stdin);
    texto[strcspn(texto, "\n")] = '\0';
}
void imprimeLista(Lista l) // Função responsável por imprimir os itens.
{
    int i;
    printf("\nItens da lista\n");
    for (i = 0; i < MaxItens && strlen(l[i]) > 0; i++)
        printf("\n%s", l[i]);
}

int contaLista(Lista l) // int indica que a função retorna um número inteiro.
{
    int i;
    for (i = 0; i < MaxItens && strlen(l[i]) > 0; i++);
    return (i);
}

void insereLista(Lista l, char *item) // Insere um item na primeira posição livre.
{
    int i;
    for (i = 0; i < MaxItens && strlen(l[i]) > 0; i++)
        ;
    if (i < MaxItens) // if executa o bloco quando a condição é verdadeira.
        strcpy(l[i], item);
    else // else executa quando a condição do if é falsa.
        printf("Lista cheia, não pode inserir");
}

void retiraLista(Lista l, char *item) // Remove o item e reorganiza a lista.
{
    int i;
    //Procura o elemento "item" na lista
    //Encerra a busca se chegar ao final do espaço, ou
    //se encontrar um elemento vazio, ou
    //se encontrar o elemento "item"
    for (i = 0; i < MaxItens && strlen(l[i]) > 0 &&(strcmp(l[i], item) != 0);i++);


    // Pode sair do laco por conta de tres razoes.
    if (i < MaxItens && (strcmp(l[i], item) == 0))
    { // Encontrou o elemento buscado
        printf("\nItem (%s) encontrado, removendo", item);
        if (i < (MaxItens - 1))
        { // Tem elementos depois dele, puxa para cima
            for (; i < (MaxItens - 1) && strlen(l[i]) > 0; i++)
                strcpy(l[i], l[i + 1]);
        }
        // Zera o último elemento do espaço da lista
        l[MaxItens - 1][0] = '\0';
    }
    else // Não encontrou o elemento buscado
        printf("\nItem (%s) não encontrado", item);
}

int main() // main é o ponto de início da execução do programa.
{
    Lista Lista;

    int opcao;
    int contador;
    char item[TamItem];
    char opcao[10];

    criaLista(Lista);
    opcao = 1;
    while (opcao != 0)
    { // while repete o menu enquanto a opção não for zero.
        printf("\nLista de strings com alocacao estatica");
        printf("\n\n1 - Inserir item");
        printf("\n2 - Imprimir lista");
        printf("\n3 - Retirar item");
        printf("\n4 - Tamanho da lista");
        printf("\n0 - Encerrar\n");

        printf("\nOpcao: ");

        leString(opcao, 8);
        sscanf(opcao, "%d", &opcao);

        switch (opcao)
        { // switch escolhe uma ação conforme o valor de op.

        case 1: // case 1: inserir item.

            printf("\nEntre com o item a inserir : ");
            leString(item, TamItem);
            insereLista(Lista, item);
            break;

        case 2: // case 2: imprimir lista.
            imprimeLista(Lista);
            break;

        case 3: // case 3: retirar item.

            printf("\nEntre com o item a retirar: ");
            leString(item, TamItem);
            retiraLista(Lista, item);
            break;

        case 4: // case 4: contar itens.

            contador = contaLista(Lista);
            printf("\nTamanho da lista: %d", contador);
            break;

        case 0: // case 0: encerrar o programa.
            printf("\nPrograma encerrado!");
            break;

        default: // Executado quando nenhuma opção é válida.
            printf("\nOpcao invalida!");
            break;
        }
    }

    return 0; // return encerra main informando execução bem-sucedida.
}
