#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

typedef No *Lista;

Lista insereLista(Lista l, int e)
{
    Lista novo, p, ant;
    novo = malloc(sizeof(No));
    novo->valor = e;
    
    p = l;
    ant = NULL;

    while ((p != NULL) && (p->valor < e))
    {
        ant = p;
        p = p->prox;
    }

    if (ant == NULL)
    {
        novo->prox = p;
        l = novo;
    }
    else
    {
        novo->prox = p;
        ant->prox = novo;
    }
    return l;
}
Lista retiraLista(Lista l, int e)
{
    Lista p,
    ant;
    p = l;
    ant = l;

    while ((p != NULL) && (p->valor != e))
    {
        ant = p;
        p = p->prox;
    }

    if (p != NULL)
    {
        if (p == ant)
        {
            l = p->prox;
            free(p);
        }
        else
        {
            ant->prox = p->prox;
            free(p);
        }
    
    }
    return (l);
}
Lista buscaLista(Lista l, int e)
{
    Lista p;
    p = l;
    while ((p != NULL) && (p->valor != e))
    {
        p = p->prox;
    }
    return (p);
}
void imprimeLista(Lista l)
{
    Lista p;
    printf("\nItens da lista\n");
    p = l;
    while (p != NULL)
    {
        printf("%d - ", p->valor);
        p = p->prox;
    }
    printf("\n");
}
int contaLista(Lista l)
{
    Lista p;
    int cont = 0;
    p = l;
    while (p != NULL)
    {
        cont++;
        p = p->prox;
    }
    return cont;
}
Lista criaLista()
{
return NULL;
}

int main() {
    Lista lista = criaLista();
    int opcao;
    int valor;
Lista achado;

    do {
        printf("\n1 - Inserir");
        printf("\n2 - Retirar");
        printf("\n3 - Buscar");
        printf("\n4 - Imprimir");
        printf("\n5 - Contar");
        printf("\n0 - Sair");
        printf("\nEscolha: \n");
        scanf("%d", &opcao);

        switch (opcao) {
    
    case 1:
        printf("Valor: ");
        scanf("%d", &valor);
        lista = insereLista(lista, valor);
        break;
    case 2:
        printf("Valor a retirar: ");
        scanf("%d", &valor);
        lista = retiraLista(lista, valor);
        break;
    case 3:
        printf("Valor a buscar: ");
        scanf("%d", &valor);
        achado = buscaLista(lista, valor);
        if (achado != NULL) {
            printf("Encontrado! Endereço: %p\n", (void *)achado);
        } else {
            printf("Retorno: NULL (valor nao existe)\n");
        }
        break;
    case 4:
        imprimeLista(lista);
        break;
    case 5:
        printf("Numero de elementos: %d\n", contaLista(lista));
        break;
    case 0:
        printf("Saindo...\n");
        break;
    default:
        printf("Opcao Invalida\n");
    }
} while (opcao !=0);

while (lista != NULL) // fecha o do-while
{
    Lista temp = lista;
    lista = lista->prox;
    free(temp);
}

return 0;
}