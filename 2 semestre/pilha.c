#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

typedef struct elemento
{
    int dado;
    struct elemento *prox;
} *Pilha;

int pilhaVazia(Pilha p)
{
    if (p == NULL)
        return (TRUE);
    else
        return (FALSE);
}
Pilha empilha(Pilha p, int e)
{
    Pilha novo;
    novo = malloc(sizeof(struct elemento));
    novo->dado = e;
    novo->prox = p;
    return (novo);
}
Pilha desempilha(Pilha p, int *e)
{
    Pilha ap;
    if (!pilhaVazia(p))
    {
        *e = p->dado;
        ap = p;
        p = p->prox;
        free(ap);
    }
    else
    {
        *e = -1;
        printf("\nPilha Vazia");
    }
    return (p);
}
void imprimePilha(Pilha p)
{
    Pilha ap;
    printf("\nItens da pilha\n");
    ap = p;
    while (ap != NULL)
    {
        printf("%d - ", ap->dado);
        ap = ap->prox;
    }
    printf("\n");
}

Pilha criaPilha()
{
    return NULL;
}

int main() {
    Pilha p = criaPilha();
    int valor;
    int opcao;

    do {
        printf("\n1 - Empilhar");
        printf("\n2 - Desempilhar");
        printf("\n3 - Verificar se esta vazia");
        printf("\n4 - Imprimir");
        printf("\n0 - Sair");
        printf("\nEscolha: ");

        scanf("%d", &opcao);
        switch (opcao) {
        case 1:
            printf("Valor: ");
            scanf("%d", &valor );
            p = empilha(p, valor);
            break;
        case 2:
            p = desempilha(p, &valor);
            if (valor != -1 || !pilhaVazia(p)) {
                printf("Saiu: %d\n", valor);
            }
            break;
        case 3:
            if (pilhaVazia(p)) {
                printf("A pilha esta vazia\n");
            } else {
                printf("A pilha NAO esta vazia\n");
            }
            break;
        case 4:
            imprimePilha(p);
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao Invalida\n");
        }
    } while (opcao != 0);

    while (!pilhaVazia(p)) {
        p = desempilha(p, &valor);
        }

        return 0;
    }

