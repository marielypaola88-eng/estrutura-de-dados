#ifndef ALUNO_H
#define ALUNO_H

#define ARQUIVO_ALUNOS "alunos.bin"
#define MAX_ALUNOS 40

typedef struct
{
    char nome[40];
    int matricula;
    float notas;
    int faltas;
    float media;
    int situacao;
} Aluno;

typedef struct
{
    Aluno cadastro[MAX_ALUNOS];
    int cont;
} Turma;

void listarAlunos(const Aluno turma[], int total);
void carregarDados(Turma *turma);
void inserirAluno(Turma *turma);
void salvarDados(const Turma *turma);

#endif