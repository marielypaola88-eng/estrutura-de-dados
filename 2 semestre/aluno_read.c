#include <stdio.h>
#include "aluno.h"

void listarAlunos(const Aluno turma[], int total)
{
    if (total == 0)
    {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    for (int i = 0; i < total; i++)
    {
        printf("\nMatricula: %d\n", turma[i].matricula);
        printf("Nome: %s\n", turma[i].nome);
        printf("Media: %.1f\n", turma[i].media);
        printf("Situacao: %s\n", turma[i].situacao ? "Aprovado" : "Reprovado");
    }
}

void carregarDados(Turma *turma)
{
    FILE *arquivo = fopen(ARQUIVO_ALUNOS, "rb");

    if (arquivo == NULL)
    {
        printf("\nNao foi possivel abrir o arquivo de alunos.\n");
        return;
    }

    turma->cont = fread(turma->cadastro, sizeof(Aluno), MAX_ALUNOS, arquivo);
    fclose(arquivo);

    printf("\n%d aluno(s) carregado(s) com sucesso!\n", turma->cont);
}