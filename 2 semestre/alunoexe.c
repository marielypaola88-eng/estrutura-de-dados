#include <stdio.h>  // Biblioteca padrão de entrada/saída (printf, scanf, fopen, etc.)
#include <string.h> // Biblioteca para manipulação de strings (strcspn, etc.)

/*1. Inserir alunos. Função que lê os dados do aluno (nome, matrícula, notas e faltas), calcula a média e a situação, e mantém armazenados no vetor da turma.
2. Exibir alunos. Função que imprime na tela os dados de todos os alunos da turma.
3. Salvar dados. Função que grava em arquivo os dados dos alunos.
4. Carrega dados. Função que lê o arquivo de dados dos alunos e armazena em memória, na estrutura de alunos.
5. Sair do programa. */

// Struct (estrutura) que representa UM aluno, agrupando vários dados relacionados
typedef struct
{
    char nome[40]; // Vetor de caracteres (string) para o nome, com espaço para até 39 letras + terminador
    int matricula; // Número inteiro da matrícula do aluno
    float notas;   // Nota do aluno (número com casas decimais)
    int faltas;    // Quantidade de faltas do aluno
    float media;   // Média final calculada do aluno
    int situacao;  // Situação final: 1 = aprovado, 0 = reprovado
} Aluno;

// Struct que representa a TURMA inteira: um vetor de alunos + um contador de quantos já foram cadastrados
typedef struct
{
    Aluno cadastro[40]; // Vetor que pode guardar até 40 alunos (array de structs Aluno)
    int cont;           // Contador de quantos alunos já estão cadastrados nesse vetor
} Turma;

// Função utilitária para "limpar" o buffer do teclado (usada depois de scanf, por exemplo)
void limparBuffer(void)
{
    int c; // Variável para guardar cada caractere lido
    // Lê caractere por caractere até encontrar quebra de linha ('\n') ou fim de arquivo (EOF)
    while ((c = getchar()) != '\n' && c != EOF)
    {
        // Corpo vazio: o objetivo é só "descartar" os caracteres, sem fazer nada com eles
    }
}

// Função para ler uma linha de texto do teclado de forma segura
void leString(char texto[], int tamanho)
{
    fgets(texto, tamanho, stdin); // Lê uma linha inteira (inclusive espaços) do teclado, limitando ao "tamanho"

    // fgets guarda o "\n" (Enter) dentro da string; a linha abaixo localiza e remove esse "\n"
    texto[strcspn(texto, "\n")] = '\0'; // Substitui o "\n" por '\0' (fim de string), removendo-o
}

// Função que recebe UM aluno (cópia) e imprime seus dados formatados
void imprimeDadosAlunos(Aluno func)
{
    printf("\nNome: %s", func.nome);             // Imprime o nome (string)
    printf("\n- Matricula: %d", func.matricula); // Imprime a matrícula (inteiro)
    printf("\n- Notas: %.2f", func.notas);       // Imprime a nota com 2 casas decimais
    printf("\n- Faltas: %d", func.faltas);       // Imprime o número de faltas
    printf("\n- Media: %.2f", func.media);       // Imprime a média com 2 casas decimais

    // Verifica o valor do campo "situacao" para decidir o texto a exibir
    if (func.situacao == 1)
    {
        printf("\n- Situacao: Aprovado");
    }
    else
    {
        printf("\n- Situacao: Reprovado");
    }

    printf("\n"); // Pula uma linha ao final
}

// Função que recebe o vetor de alunos e o total cadastrado, e lista todos na tela
void listarAlunos(Aluno turma[], int total)
{
    // Percorre o vetor de alunos, do índice 0 até "total - 1"
    for (int i = 0; i < total; i++)
    {
        printf("Matricula: %d\n", turma[i].matricula); // Acessa o campo "matricula" do aluno na posição i
        printf("Nome: %s\n", turma[i].nome);           // Acessa o campo "nome" do aluno na posição i
        printf("Media: %.1f\n", turma[i].media);       // Acessa o campo "media" do aluno na posição i

        // Verifica a situação de cada aluno individualmente dentro do loop
        if (turma[i].situacao == 1)
        {
            printf("Situacao: Aprovado\n");
        }
        else
        {
            printf("Situacao: Reprovado\n");
        }
    }
}

// Função que lê os dados de UM aluno digitados pelo usuário e devolve a struct preenchida
Aluno leAluno()
{
    Aluno a;         // Cria uma struct Aluno "vazia" (ainda sem valores definidos)
    char buffer[50]; // Vetor auxiliar para ler números como texto antes de converter

    printf("\nNome:");
    leString(a.nome, sizeof(a.nome)); // Lê o nome digitado e guarda direto no campo "nome" da struct

    printf("\nMatricula:");
    leString(buffer, sizeof(buffer));   // Lê a matrícula como texto (string) no buffer
    sscanf(buffer, "%d", &a.matricula); // Converte o texto do buffer para inteiro e guarda em a.matricula

    printf("\nNotas:");
    leString(buffer, sizeof(buffer)); // Lê a nota como texto
    sscanf(buffer, "%f", &a.notas);   // Converte o texto para float (decimal) e guarda em a.notas

    printf("\nFaltas:");
    leString(buffer, sizeof(buffer)); // Lê as faltas como texto
    sscanf(buffer, "%d", &a.faltas);  // Converte o texto para inteiro e guarda em a.faltas

    // A média, neste programa, é simplesmente igual ao valor informado em "notas"
    a.media = a.notas;

    // Regra de negócio: aprovado se média >= 6.0 E faltas <= 20; caso contrário, reprovado
    if (a.media >= 6.0 && a.faltas <= 20)
    {
        a.situacao = 1; // 1 representa "Aprovado"
    }
    else
    {
        a.situacao = 0; // 0 representa "Reprovado"
    }

    return a; // Devolve a struct Aluno totalmente preenchida para quem chamou a função
}

// Função que insere um novo aluno dentro da struct Turma (recebida por ponteiro, para poder alterá-la)
void inserirAluno(Turma *turma)
{
    // Verifica se a turma já atingiu o limite máximo de 40 alunos
    if (turma->cont >= 40)
    {
        printf("\nA turma esta cheia!\n");
        return; // Encerra a função aqui, sem inserir ninguém
    }

    Aluno aluno; // Variável temporária para guardar o aluno recém-lido

    aluno = leAluno(); // Chama a função que lê os dados do aluno pelo teclado

    turma->cadastro[turma->cont] = aluno; // Guarda o aluno na próxima posição livre do vetor da turma

    turma->cont++; // Incrementa o contador, pois agora há mais um aluno cadastrado

    printf("\nAluno cadastrado com sucerro!\n"); // Mensagem de confirmação (obs: "sucerro" é um erro de digitação de "sucesso")
}

// Função que salva todos os dados da turma em um arquivo binário no disco
void salvarDados(Turma *turma)
{
    FILE *arq; // Ponteiro que vai representar o arquivo aberto

    arq = fopen("alunos.bin", "wb"); // Abre (ou cria) o arquivo "alunos.bin" em modo escrita binária ("wb")

    // Verifica se o arquivo foi aberto com sucesso
    if (arq == NULL)
    {
        printf("\nNao foi possivel abrir o arquivo!\n");
        return; // Se não conseguiu abrir, encerra a função
    }

    // Escreve no arquivo todos os alunos cadastrados de uma só vez
    fwrite(
        turma->cadastro, // Endereço de onde os dados serão lidos (o vetor de alunos)
        sizeof(Aluno),   // Tamanho de cada elemento (tamanho de UM Aluno)
        turma->cont,     // Quantidade de elementos a gravar (quantos alunos existem)
        arq              // Arquivo de destino
    );

    fclose(arq); // Fecha o arquivo, liberando o recurso e garantindo que os dados foram gravados

    printf("\nDados salvos com sucesso!\n");
}

// Função que carrega os dados da turma a partir do arquivo salvo anteriormente
void carregarDados(Turma *turma)
{
    FILE *arq; // Ponteiro para o arquivo

    arq = fopen("alunos.bin", "rb"); // Abre o arquivo "alunos.bin" em modo leitura binária ("rb")

    // Verifica se o arquivo existe/foi aberto com sucesso
    if (arq == NULL)
    {
        printf("\nNao foi possivel abrir o arquivo!\n");
        return; // Se não existir o arquivo, encerra a função
    }

    // Lê do arquivo até 40 alunos e guarda no vetor "cadastro";
    // fread devolve quantos elementos foram realmente lidos, que é guardado em turma->cont
    turma->cont = fread(
        turma->cadastro, // Onde os dados lidos serão armazenados
        sizeof(Aluno),   // Tamanho de cada elemento
        40,              // Quantidade máxima de elementos a tentar ler
        arq              // Arquivo de origem
    );

    fclose(arq); // Fecha o arquivo depois de ler

    printf("\nDados carregados com sucesso!\n");
}

// Função principal: ponto de entrada do programa
int main()
{
    Turma turma; // Cria a struct Turma que vai guardar todos os alunos
    int opcao;   // Variável para guardar a opção escolhida no menu

    turma.cont = 0; // Inicializa o contador de alunos em 0 (turma começa vazia)

    // Loop "faça-enquanto": repete o menu até o usuário escolher a opção 5 (Sair)
    do
    {
        // Exibe as opções do menu na tela
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1 - Inserir aluno\n");
        printf("2 - Exibir alunos\n");
        printf("3 - Salvar dados\n");
        printf("4 - Carregar dados\n");
        printf("5 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao); // Lê o número digitado pelo usuário e guarda em "opcao"
        getchar();           // Consome o "Enter" (\n) que ficou no buffer após o scanf

        // Estrutura de decisão que direciona para a ação correspondente à opção escolhida
        switch (opcao)
        {
        case 1:
            inserirAluno(&turma); // Chama a função de inserir, passando o endereço da turma
            break;                // Encerra este case, evitando "cair" no próximo

        case 2:
            listarAlunos(turma.cadastro, turma.cont); // Passa o vetor de alunos e quantos existem
            break;

        case 3:
            salvarDados(&turma); // Salva os dados em arquivo
            break;

        case 4:
            carregarDados(&turma); // Carrega os dados do arquivo
            break;

        case 5:
            printf("\nSaindo do programa...\n"); // Apenas avisa que vai sair; o loop também vai parar
            break;

        default:
            printf("\nOpcao invalida!\n"); // Executado se a opção não corresponder a nenhum case acima
        }

    } while (opcao != 5); // Repete o menu enquanto a opção escolhida não for 5

    return 0; // Indica que o programa terminou sem erros
}