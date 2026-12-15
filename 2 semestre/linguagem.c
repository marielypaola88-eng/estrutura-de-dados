#include <stdio.h>

/* estrutura de dados para armazenar a linguagem

# Compilar
gcc -g hello.c -o hello.app
# Executar
./hello.app

## Struct */

/*formatacao 
-texto (w)
-binario(wb)
/
Modularizacao e alocacao dinamica

-adicionar dados ao arquivo (ab)
-alocacao dinamica
-modularizacao 

Alocacao dinamica
-fopen
-fseek (descobrir o tamanho do arquivo)
-malloc (alocacao da memoria)
-fread
-fclose
Manipulacao de dados (parte 2):

atualizacao (update)
busca (find)
/*Tipos primitivos:

- int: inteiro
- float: ponto flutuante
- char: caractere 
- bool: booleano (verdadeiro ou falso)
- char[]: array de caracteres (string)

## Tipos abstratos de dados

- Struct: estrutura de dados composta por diferentes tipos de dados */



/*Funcionario ==> Tipo de dados

- Salario: float
- Nome: char[]
- id: int
- nascimento: char[]

Pessoa ==> Tipo de dados

- Nome: char[]
- cpf: char[]
- nascimento: char[]
- rg: char[]

Aluno ==> Tipo de dados

- Nome: char[]
- cpf: char[]
- nascimento: char[]
- matricula: int

Professor ==> Tipo de dados

- Nome: char[]
- cpf: char[]
- nascimento: char[]
- pis_pasep: char[]
- instituicao: char[]

struct Funcionario {
    float salario; // numeros decimais 5340.50
    char nome[100];
    long id;
    char nascimento[10]; // formato dd/mm/yyyy
}; */

#include <stdio.h>

/*
    Tipos primitivos em C:
    - int: números inteiros
    - float: números decimais (ponto flutuante)
    - char: caractere único
    - char[]: array de caracteres (string)
    - bool: verdadeiro ou falso (precisa incluir <stdbool.h>)
    
    Tipos abstratos de dados:
    - struct: estrutura que agrupa diferentes tipos de dados
*/

/* Definição da struct Funcionario */
struct Funcionario {
    float salario;        // salário em reais (ex: 5340.50)
    char nome[100];       // nome do funcionário
    int id;               // identificador único
    char nascimento[11];  // data de nascimento no formato dd/mm/yyyy
};

/* Definição da struct Pessoa */
struct Pessoa {
    char nome[100];
    char cpf[15];
    char nascimento[11];
    char rg[15];
};

/* Definição da struct Aluno */
struct Aluno {
    char nome[100];
    char cpf[15];
    char nascimento[11];
    int matricula;        // número de matrícula
};

/* Definição da struct Professor */
struct Professor {
    char nome[100];
    char cpf[15];
    char nascimento[11];
    char pis_pasep[20];   // número do PIS/PASEP
    char instituicao[100]; // instituição onde trabalha
};

int main() {
    // Exemplo de uso da struct Funcionario
    struct Funcionario f1;
    f1.salario = 5340.50;
    f1.id = 1;
    snprintf(f1.nome, sizeof(f1.nome), "Carlos Silva");
    snprintf(f1.nascimento, sizeof(f1.nascimento), "12/05/1985");

    printf("Funcionario:\n");
    printf("Nome: %s\n", f1.nome);
    printf("Salário: R$ %.2f\n", f1.salario);
    printf("ID: %d\n", f1.id);
    printf("Nascimento: %s\n", f1.nascimento);

    return 0;
}
