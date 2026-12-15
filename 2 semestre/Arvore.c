#include <stdio.h>
#include <stdlib.h>

// Definição do tipo Arvore
typedef struct Elemento *Arvore;
struct Elemento
{
    int dado;
    struct Elemento *esq;
    struct Elemento *dir;
};
// funcao para inserir
void insereArvore(Arvore *a, int valor)
{

    if ((*a) == NULL)
    {
        (*a) = (Arvore)malloc(sizeof(struct Elemento));

        (*a)->dado = valor;
        (*a)->esq = NULL;
        (*a)->dir = NULL;
    }
    else if (valor < (*a)->dado)
        insereArvore(&((*a)->esq), valor);
    else if (valor > (*a)->dado)

        insereArvore(&((*a)->dir), valor);
    else
        printf("\nValor ja existe... tente outro.\n");
}
Arvore menorValor(Arvore a)
{
    Arvore atual = a;
    while (atual != NULL && atual->esq != NULL)
    {
        atual = atual->esq;
    }
    return atual;
}
// Funcao para buscar
Arvore buscaArvore(Arvore a, int valor)
{
    if (a == NULL)
    {
        return NULL;
    }
    else if (valor < a->dado)
        return buscaArvore(a->esq, valor);
    else if (valor > a->dado)
        return buscaArvore(a->dir, valor);
    else
        return a;
}
void preOrdem(Arvore a)
{
    if (a != NULL)
    {
        printf("\n%d", a->dado);
        preOrdem(a->esq);
        preOrdem(a->dir);
    }
}
void inOrdemAsc(Arvore a)
{
    if (a != NULL)
    {
        inOrdemAsc(a->esq);
        printf("\n%d", a->dado);
        inOrdemAsc(a->dir);
    }
}

void posOrdem(Arvore a)
{
    if (a != NULL)
    {
        posOrdem(a->esq);
        posOrdem(a->dir);
        printf("\n%d", a->dado);
    }
}
void antecessor(Arvore a, Arvore *x)
{
    Arvore aux;

    if ((*x)->dir != NULL)
    {

        antecessor(a, &((*x)->dir));
    }
    else
    {
        a->dado = (*x)->dado;
        aux = *x;
        *x = aux->esq;
        free(aux);
    }
}
void retiraArvore(Arvore *a, int valor)
{
    Arvore aux;

    if (*a != NULL)
    {
        if (valor > ((*a)->dado))
        {
            retiraArvore(&((*a)->dir), valor);
        }
        else if (valor < ((*a)->dado))
        {
            retiraArvore(&((*a)->esq), valor);
        }
        else
        {
            if ((*a)->dir == NULL)
            {
                aux = (*a);
                *a = aux->esq;
                free(aux);
            }
            else if ((*a)->esq == NULL)
            {
                aux = (*a)->dir;
                free(*a);
                *a = aux;
            }
            else
            {
                antecessor(*a, &((*a)->esq));
            }
        }
    }
}

int main()
{
    Arvore raiz = NULL;
    int opcao, valor;

    do
    {
        printf("\n\n--- MENU ARVORE BINARI ---\n");
        printf("1 - Inserir um elemento na arvore\n");
        printf("2 - Retirar um elemento da arvore\n");
        printf("3 - Buscar um elemento na arvore\n");
        printf("4 - Imprimir todos os elemento da arvore em pre-ordem\n");
        printf("5 - Imprimir todos os elemento da arvore em ordem crescente\n");
        printf("6 - Imprimir todos os elemento da arvore em ordem pos-ordem\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

    switch (opcao)
        {
        case 1:
            printf("Digite o valor inteiro para inserir: ");
            scanf("%d", &valor);
            insereArvore(&raiz, valor);
            break;

        case 2:
            printf("Digite o valor inteiro para retirar: ");
            scanf("%d", &valor);
            if (buscaArvore(raiz, valor) != NULL)
            {
                retiraArvore(&raiz, valor); // Correção feita aqui
                printf("\nElemento retirado com sucesso!\n");
            }
            else
            {
                printf("\nElemento nao encontrado na arvore.\n");
            }
            break;

        case 3:
            printf("Digite o valor inteiro para buscar: ");
            scanf("%d", &valor);
            if (buscaArvore(raiz, valor) != NULL)
            {
                printf("\nSaida: o elemento %d EXISTE na arvore.\n", valor);
            }
            else
            {
                printf("\n Saida: o elemento %d NAO EXISTE na arvore.\n", valor);
            }
            break;

        case 4:
            printf("\nPre-ordem: ");
            preOrdem(raiz);
            printf("\n");
            break;

        case 5:
            printf("\nOrdem crescente: ");
            inOrdemAsc(raiz);
            printf("\n");
            break;

        case 6:
            printf("\nPos-ordem: ");
            posOrdem(raiz);
            printf("\n");
            break;

        case 0:
            printf("\nEncerrando o programa...\n");
            break;

        default:
            printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}