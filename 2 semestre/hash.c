#include <stdio.h>
#include <stdlib.h>

#define TAM_HASH 11

// Nó da lista encadeada de números inteiros
typedef struct No {
    int chave;
    struct No *proximo;
} No;

typedef No* Lista;

// --- OPERAÇÕES DA LISTA ENCADEADA ---

Lista criaLista(void) {
    return NULL;
}

// Insere um inteiro no início da lista encadeada e retorna a nova cabeça
Lista insereLista(Lista l, int valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return l;
    }
    novo->chave = valor;
    novo->proximo = l;
    return novo;
}

Lista buscaLista(Lista l, int valor) {
    No *atual = l;
    while (atual != NULL) {
        if (atual->chave == valor) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

Lista retiraLista(Lista l, int valor) {
    No *anterior = NULL;
    No *atual = l;

    while (atual != NULL && atual->chave != valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Elemento %d nao encontrado na lista.\n", valor);
        return l;
    }

    if (anterior == NULL) {
        l = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    printf("Elemento %d removido com sucesso.\n", valor);
    return l;
}

void imprimeLista(Lista l) {
    No *atual = l;
    if (atual == NULL) {
        printf("[VAZIO]");
        return;
    }
    while (atual != NULL) {
        printf("%d -> ", atual->chave);
        atual = atual->proximo;
    }
    printf("NULL");
}

void liberaLista(Lista l) {
    No *atual = l;
    while (atual != NULL) {
        No *temp = atual;
        atual = atual->proximo;
        free(temp);
    }
}

// --- OPERAÇÕES DA TABELA HASH ---

int hash(int chave) {
    int indice = chave % TAM_HASH;
    if (indice < 0) {
        indice += TAM_HASH;
    }
    return indice;
}

void criaHash(Lista *h) {
    for (int i = 0; i < TAM_HASH; i++) {
        h[i] = criaLista();
    }
}

void insereHash(Lista *h, int valor) {
    int i = hash(valor);
    h[i] = insereLista(h[i], valor);
    printf("Elemento %d inserido no indice [%d].\n", valor, i);
}

Lista buscaHash(Lista *h, int valor) {
    int i = hash(valor);
    return buscaLista(h[i], valor);
}

void retiraHash(Lista *h, int valor) {
    int i = hash(valor);
    h[i] = retiraLista(h[i], valor);
}

void imprimeHash(Lista *h) {
    printf("\n=== Imprimindo as listas do hash h ===\n");
    for (int i = 0; i < TAM_HASH; i++) {
        printf("h[%2d]: ", i);
        imprimeLista(h[i]);
        printf("\n");
    }
    printf("======================================\n");
}

void liberaHash(Lista *h) {
    for (int i = 0; i < TAM_HASH; i++) {
        liberaLista(h[i]);
        h[i] = NULL;
    }
}

// --- MENU PRINCIPAL ---

int main(void) {
    Lista h[TAM_HASH];
    criaHash(h);

    int opcao = -1;
    int valor;

    while (opcao != 0) {
        printf("\n1 - Inserir um elemento no hash\n");
        printf("2 - Retirar um elemento do hash\n");
        printf("3 - Buscar um elemento no hash\n");
        printf("4 - Imprimir todos os elementos do hash\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            printf("Entrada invalida.\n");
            opcao = -1;
            continue;
        }

        switch (opcao) {
            case 1:
                printf("Digite o numero inteiro para inserir: ");
                scanf("%d", &valor);
                insereHash(h, valor);
                break;

            case 2:
                printf("Digite o numero inteiro para retirar: ");
                scanf("%d", &valor);
                retiraHash(h, valor);
                break;

            case 3:
                printf("Digite o numero inteiro para buscar: ");
                scanf("%d", &valor);
                if (buscaHash(h, valor) != NULL) {
                    printf("O elemento %d EXISTE no hash (indice [%d]).\n", valor, hash(valor));
                } else {
                    printf("O elemento %d NAO EXISTE no hash.\n", valor);
                }
                break;

            case 4:
                imprimeHash(h);
                break;

            case 0:
                liberaHash(h);
                printf("Memoria liberada. Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    }

    return 0;
}