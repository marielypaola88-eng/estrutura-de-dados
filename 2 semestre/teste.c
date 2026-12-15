#include<stdio.h>

// Definicao de registro para um funcionario
// Usamos typedef para que possamos declarar variaveis do tipo Funcionario
typedef struct {
    float salario;          // salario atual do funcionario
    char nome[100];         // nome completo
    long id;                // identificador unico do funcionario
    char nascimento[11];    // data de nascimento no formato DD/MM/YYYY
} Funcionario;

// Definicao de registro para um cliente bancario (correntista)
// O typedef permite usar apenas Correntista em vez de struct Correntista
typedef struct {
    long id;                // chave identificadora do correntista
    char nome[100];         // nome completo do cliente
    char cpf[15];           // CPF em formato de string
    char agencia[10];       // numero da agencia
    long conta;             // numero da conta
    float saldo;            // saldo atual em reais
    char nascimento[11];    // data de nascimento no formato DD/MM/YYYY
} Correntista;

// Imprime os dados basicos de um funcionario
void imprimeDadosFuncionario(Funcionario func) {
    printf("\nNome: %s\n\t- Salario: %.2f\n\t- Data de nascimento: %s\n",
           func.nome, func.salario, func.nascimento);
}

// Imprime os dados completos de um correntista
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

// Imprime apenas o nome e o saldo do correntista
void imprimeSaldoCorrentista(Correntista cliente) {
    printf("%s - Saldo: R$ %.2f\n", cliente.nome, cliente.saldo);
}

// Realiza uma transferencia de valor entre dois correntistas
// O remetente perde o valor e o destinatario recebe o valor
void transferir(Correntista *remetente, Correntista *destinatario, float valor) {
    if (remetente->saldo >= valor) {
        remetente->saldo -= valor;
        destinatario->saldo += valor;
    }
}

int main() {
    // Exemplo de uso da estrutura Funcionario
    Funcionario jose = {
        1300.3f,
        "Jose",
        10,
        "10/10/2010"        
    };

    imprimeDadosFuncionario(jose);
    jose.salario += 200; // aumenta salario
    imprimeDadosFuncionario(jose);
    jose.salario += 300; // aumenta salario novamente
    imprimeDadosFuncionario(jose);

    // Criacao de um vetor de funcionarios (exemplo de registro de registros)
    Funcionario funcionarios[3];
    funcionarios[0] = jose;

    // Criacao dos correntistas para a transferencia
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

    // Imprime saldos antes da transferencia
    printf("\nAntes da transferencia:\n");
    imprimeSaldoCorrentista(joseCliente);
    imprimeSaldoCorrentista(mariaCliente);

    // Realiza a transferencia de Jose para Maria no valor de R$ 300,00
    transferir(&joseCliente, &mariaCliente, 300.00f);

    // Imprime saldos depois da transferencia
    printf("\nDepois da transferencia:\n");
    imprimeSaldoCorrentista(joseCliente);
    imprimeSaldoCorrentista(mariaCliente);

    return 0;
}
