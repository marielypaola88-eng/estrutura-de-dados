#include <stdio.h>

typedef struct {
    int id;
    char chave[20];
    double saldo;
} Cliente;

void transferir(Cliente *remetente, Cliente *destinatario, double valor) {
    printf("Saldo antes da transferência:\n");
    printf("%s: R$ %.2f\n", remetente->chave, remetente->saldo);
    printf("%s: R$ %.2f\n\n", destinatario->chave, destinatario->saldo);

    if (remetente->saldo >= valor) {
        remetente->saldo -= valor;
        destinatario->saldo += valor;
    } else {
        printf("Transferência não realizada. Saldo insuficiente.\n");
    }

    printf("Saldo após a transferência:\n");
    printf("%s: R$ %.2f\n", remetente->chave, remetente->saldo);
    printf("%s: R$ %.2f\n", destinatario->chave, destinatario->saldo);
}

int main() {
    Cliente jose = {1, "Jose", 800.00};
    Cliente maria = {2, "Maria", 1000.00};

    transferir(&jose, &maria, 300.00);

    return 0;
}

