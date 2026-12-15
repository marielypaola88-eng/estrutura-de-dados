#include <stdio.h>
#include <string.h>
#include "aluno.h"

static void lerString(char texto[], int tamanho)
{
    if (fgets(texto, tamanho, stdin) != NULL)
    {
        texto[strcspn(texto, "\n")] = '\0';
    }
}

static Aluno leAluno(void)
{
    Aluno aluno = {0};
    char buffer[50];

    printf("\nNome: ");
    lerString(aluno.nome, sizeof(aluno.nome));

    printf("Matricula: ");
    lerString(buffer, sizeof(buffer));
    sscanf(buffer, "%d", &aluno.matricula);

    printf("Notas: ");
    lerString(buffer, sizeof(buffer));
    sscanf(buffer, "%f", &aluno.notas);

    printf("Faltas: ");
    lerString(buffer, sizeof(buffer));
    sscanf(buffer, "%d", &aluno.faltas);

    aluno.media = aluno.notas;
    aluno.situacao = aluno.media >= 6.0f && aluno.faltas <= 20;
    return aluno;
}

void inserirAluno(Turma *turma)
{
    if (turma->cont >= MAX_ALUNOS)
    {
        printf("\nA turma esta cheia!\n");
        return;
    }

    turma->cadastro[turma->cont] = leAluno();
    turma->cont++;
    printf("\nAluno cadastrado com sucesso!\n");
}

void salvarDados(const Turma *turma)
{
    FILE *arquivo = fopen(ARQUIVO_ALUNOS, "wb");

    if (arquivo == NULL)
    {
        printf("\nNao foi possivel abrir o arquivo de alunos.\n");
        return;
    }

    fwrite(turma->cadastro, sizeof(Aluno), turma->cont, arquivo);
    fclose(arquivo);
    printf("\nDados salvos com sucesso!\n");
}

int main(void)
{
    Turma turma = {0};
    int opcao;

    do
    {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1 - Inserir aluno\n");
        printf("2 - Exibir alunos\n");
        printf("3 - Salvar dados\n");
        printf("4 - Carregar dados\n");
        printf("5 - Sair\n");
        printf("\nEscolha uma opcao: ");

        if (scanf("%d", &opcao) != 1)
        {
            opcao = 0;
        }
        while (getchar() != '\n' && !feof(stdin))
        {
        }

        switch (opcao)
        {
        case 1:
            inserirAluno(&turma);
            break;
        case 2:
            listarAlunos(turma.cadastro, turma.cont);
            break;
        case 3:
            salvarDados(&turma);
            break;
        case 4:
            carregarDados(&turma);
            break;
        case 5:
            printf("\nSaindo do programa...\n");
            break;
        default:
            printf("\nOpcao invalida!\n");
        }
    } while (opcao != 5);

    return 0;
}