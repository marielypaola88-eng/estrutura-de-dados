#include<stdio.h>

typedef struct {
    float salario;
    char nome[100];
    long id;
    char nascimento[11];
} Funcionario;

typedef struct {
    long id;
    char nome[100];
    char cpf[15];
    char agencia[10];
    long conta;
    float saldo;
    char nascimento[11];
} Correntista;

void imprimeDadosFuncionario(Funcionario func) {
    printf("\nNome: %s\n\t- Salario: %.2f\n\t- Data de nascimento: %s\n",
           func.nome, func.salario, func.nascimento);
}

void imprimeDadosCorrentista(Correntista cliente) {
    printf("\nCliente: %s\n\t- ID: %ld\n\t- CPF: %s\n\t- Agencia: %s\n\t- Conta: %ld\n\t- Saldo: R$ %.2f\n\t- Nascimento: %s\n",
           cliente.nome,
           cliente.id,
           cliente.cpf,
           cliente.agencia,
           cliente.conta,
           cliente.saldo,
           cliente.nascimento);
}

void imprimeSaldoCorrentista(Correntista cliente) {
    printf("%s - Saldo: R$ %.2f\n", cliente.nome, cliente.saldo);
}

void transferir(Correntista *remetente, Correntista *destinatario, float valor) {
    if (remetente->saldo >= valor) {
        remetente->saldo -= valor;
        destinatario->saldo += valor;
    }
}

int main() {
    Funcionario jose = {
        1300.3f,
        "Jose",
        10,
        "10/10/2010"
    };

    imprimeDadosFuncionario(jose);
    jose.salario += 200;
    imprimeDadosFuncionario(jose);
    jose.salario += 300;
    imprimeDadosFuncionario(jose);

    Funcionario funcionarios[3];
    funcionarios[0] = jose;

    Correntista joseCliente = {
        1,
        "Jose Silva",
        "111.222.333-44",
        "001",
        10000001,
        800.00f,
        "10/10/1990"
    };

    Correntista mariaCliente = {
        2,
        "Maria Silva",
        "555.666.777-88",
        "001",
        10000002,
        1000.00f,
        "20/05/1980"
    };

    printf("\nAntes da transferencia:\n");
    imprimeSaldoCorrentista(joseCliente);
    imprimeSaldoCorrentista(mariaCliente);

    transferir(&joseCliente, &mariaCliente, 300.00f);

    printf("\nDepois da transferencia:\n");
    imprimeSaldoCorrentista(joseCliente);
    imprimeSaldoCorrentista(mariaCliente);

    return 0;
}
