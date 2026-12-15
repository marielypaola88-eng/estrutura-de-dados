#include <stdio.h>
typedef  struct{
  float salario; // 5340.50
  char nome[100];
  long id; 
  char nascimento[10];
} Funcionario;
/*
struct Funcionario {
  float salario;
  char nome[100];
  long id; 
  char nascimento[10];
};
*/
// gcc -g registro.c -o registro.app && ./registro.app
void imprimeDadosFuncionario(Funcionario func) {
  printf("\nNome: %s  \n\t- Salario: %.2f", func.nome, func.salario);
  printf("\n\t- Data de nascimento: %s", func.nascimento);  
}
   int salva_funcionario(char nome_arquivo[], Funcionario colaborador);

    FILE *arquivo;
    
    arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL){
        printf("\nNao foi possivel abrir o arquivo")
        return 1;
    }
    fwrite(
        &colaborador,
        sizeof(Funcionario),
        1,
        arquivo
    );
    fclose( arquivo);
    return 0;

int main(){
  Funcionario jose = {
    1300.3,
    "Jose",
    10,
    "10/10/2010"
  };
  { 
  int salva_texto(char nome_arquivo[],
    char texto[]);

    FILE *arquivo;
    
    arquivo = fopen(nome_arquivo, "w");

    fwrite(
        &texto,
        sizeof(char[20]),
        1,
        arquivo
    );
    fclose( arquivo);
    return 0;
  }
//salva_funcionario("colaboradores.bin", jose);
//consultar_funcionarios("colaboradores.bin");
//salva_vetor_funcionarios("colaboradores.bin", lista);
//ler_arquivo_memoria(); //malloc
//sair();
salva_texto("texto.txt", "1234");


  return 0;
}