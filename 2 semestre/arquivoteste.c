#include <stdio.h>
#include <string.h>

typedef struct {
    float salario;
    char nome[20];
    int idade;
    char data_nascimento[20];
} Funcionario;

int salva_funcionario(char nome_arquivo[], Funcionario colaborador) {

    FILE *arquivo;

    arquivo = fopen(nome_arquivo, "wb");

    if (arquivo == NULL) {
        printf("\nNao foi possivel abrir o arquivo.\n");
        return 1;
    }

    fwrite(
        &colaborador,
        sizeof(Funcionario),
        1,
        arquivo
    );

    fclose(arquivo);

    return 0;
}

int main() {

    Funcionario jose = {
        1300.3,
        "Jose",
        10,
        "10/10/2010"
    };

    salva_funcionario("funcionario.dat", jose);

    return 0;
}