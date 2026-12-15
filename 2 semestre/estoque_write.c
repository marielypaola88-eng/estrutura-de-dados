#include <stdio.h>
#include <string.h>
#include "produto.h"
#include <time.h>

int main()
{
    int id = gerar_id();
    Produto p;

    printf("--- CADASTRO DE PRODUTO ---\n\n");

    p.id = gerar_id();
    printf("ID gerado: %d\n", p.id);

    printf("Digite o nome do produto: ");
    if (fgets(p.nome, sizeof(p.nome), stdin) == NULL) {
        return 1;
    }
    p.nome[strcspn(p.nome, "\n")] = '\0';

    printf("Digite a quantidade em estoque: ");
    if (scanf("%d", &p.quantidade) != 1) {
        return 1;
    }

    printf("Digite o valor (ex: 35.90): ");
    if (scanf("%f", &p.valor) != 1) {
        return 1;
    }

    printf("\nDados coletados:\n");
    printf("- ID: %d\n", p.id);
    printf("- Nome: '%s'\n", p.nome);
    printf("- Qtd: %d\n", p.quantidade);
    printf("- Valor: R$ %.2f\n", p.valor);

    printf("\nSalvando dados em %s\n", ARQUIVO_ESTOQUE);
    if (salvar_produto(&p, ARQUIVO_ESTOQUE) == 0) {
        printf("Sucesso!\n");
        return 0;
    }

    return 1;
}