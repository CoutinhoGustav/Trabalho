// src/main.c
#include "arquivo.h"
#include "livro.h"
#include "utils.h"
#include "vetor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===Função auxiliar  ===

static int id_ja_existe(const VetorLivros *v, int id);
static int inteiro_valido(const char *s);

// === FUNÇÕES DO MENU PRINCIPAL ===

static void cadastrar_livro(VetorLivros *v);
static void listar_livros(const VetorLivros *v);
static void buscar_livros(const VetorLivros *v);
static void remover_livro(VetorLivros *v);
static void salvar_dados(const VetorLivros *v);
static void carregar_dados(VetorLivros *v);

//FUNÇÃO PRINCIPAL

//inicializa a biblioteca, executa loop do menu e libera a memoria ao encerrar
int main(void) {
  VetorLivros biblioteca;
  vetor_inicializar(&biblioteca);
  // Carrega dados se o arquivo existir
  carregar_dados_texto(&biblioteca, "livros.txt");

  int sair = 0;
  while (!sair) {
    printf("\nSistema de Gerenciamento de Biblioteca\n");
    printf("1. Cadastrar livro\n");
    printf("2. Listar livros\n");
    printf("3. Buscar livros\n");
    printf("4. Remover livro por ID\n");
    printf("5. Salvar dados em arquivo texto (livros.txt)\n");
    printf("6. Salvar dados em arquivo binario (livros.dat)\n");
    printf("7. Carregar dados de arquivo\n");
    printf("8. Gerar relatorios\n");
    printf("9. Sair\n");
    printf("Escolha uma opcao: ");
    //usa int para detectar EOF e evitar loop infinito se a entrada encerrar
    int escolha = getchar();
    if (escolha == EOF) {
      break;
    }
    clear_input_buffer();
    switch (escolha) {
    case '1':
      cadastrar_livro(&biblioteca);
      break;
    case '2':
      listar_livros(&biblioteca);
      break;
    case '3':
      buscar_livros(&biblioteca);
      break;
    case '4':
      remover_livro(&biblioteca);
      break;
    case '5':
      salvar_dados(&biblioteca);
      break;
    case '6':
      if (salvar_dados_binario(&biblioteca, "livros.dat")==1){
         printf("Sucesso!\n");
      }
      else{
        printf("Falha!\n");
      }
      press_any_key_to_continue();
      break;
    case '7':{
      carregar_dados(&biblioteca);
      break;
    }
    case '8':
      vetor_relatorio(&biblioteca);
      press_any_key_to_continue();
      break;
    case '9':
      printf("Deseja salvar antes de sair? (s/n): ");
      char resp = getchar();
      clear_input_buffer();
      if (resp == 's' || resp == 'S') {
        salvar_dados(&biblioteca);
      }
      sair = 1;
      break;
    default:
      printf("Opcao invalida!\n");
      press_any_key_to_continue();
      break;
    }
  }
  //libera a memoria da heap
  vetor_destruir(&biblioteca);
  return 0;
}

// Função auxiliar para verificar ID duplicado no vetor (retornando 1 para duplicado e 0 se disponivel)
static int id_ja_existe(const VetorLivros *v, int id) {
  for (int i = 0; i < v->tamanho; ++i) {
    if (v->dados[i].id == id)
      return 1;
  }
  return 0;
}

// função auxiliar garante que a entrada do usuario sempre será numero
static int inteiro_valido(const char *s){
  int valido = (s[0] != '\0');
  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] < 48 || s[i] > 57) {
      valido = 0;
      return valido;
    }
  }
  return valido;
}

// coleta os dados de um livro que vai ser inserido, valida se o ID ja existe e insere ele no vetor da heap
static void cadastrar_livro(VetorLivros *v) {
  Livro l;
  char buffer[256];
  printf("\n--- Cadastro de Livro ---\n");

  //usa a função read_line para ler inteiros sem deixar \n
  printf("ID (inteiro): ");
  read_line(buffer, sizeof(buffer));
  // garante que o usuario apenas nao apertou enter e que todos os caracteres sao digitos ASCII do 0 ao 9
  if (!inteiro_valido(buffer)) {
    printf("ID invalido. Cadastro abortado.\n");
    press_any_key_to_continue();
    return;
  }
  l.id = atoi(buffer);
  if (id_ja_existe(v, l.id)) { //verifica se id já exite, caso exista retorna ao usuario
    printf("ID ja existe. Cadastro abortado.\n");
    press_any_key_to_continue();
    return;
  }

  //usa read_line para titulo, autor e categoria, assim evitando o estouro de buffer
  printf("Título: ");
  read_line(l.titulo, sizeof(l.titulo));
  printf("Autor: ");
  read_line(l.autor, sizeof(l.autor));
  printf("Ano: ");
  read_line(buffer, sizeof(buffer)); //usa a função read_line para ler inteiros sem deixar \n
  // garante que o usuario apenas nao apertou enter e que todos os caracteres sao digitos ASCII do 0 ao 9
  if (!inteiro_valido(buffer)) {
    printf("Ano invalido. Cadastro abortado.\n");
    press_any_key_to_continue();
    return;
  }
  l.ano = atoi(buffer);
  printf("Categoria: ");
  read_line(l.categoria, sizeof(l.categoria));

  //copia do registro temporario para o vetor dinamico no heap
  if (vetor_adicionar(v, &l)) {
    printf("Livro cadastrado com sucesso!\n");
  } else {
    printf("Falha ao cadastrar livro.\n");
  }
  press_any_key_to_continue();
}


//lista e exibe os livros que tem no vetor, permite ordenar por titulo/ano e não altera o vetor
static void listar_livros(const VetorLivros *v) {
    if (v->tamanho == 0) {
        printf("Nenhum livro cadastrado.\n");
        press_any_key_to_continue();
        return;
    }

    printf("\nOrdenar por (a) titulo ou (b) ano? ");
    char opt = getchar();
    clear_input_buffer();

    if (opt == 'a' || opt == 'A') {
        // Criar cópia temporária para não mudar a ordem original
        VetorLivros copia = *v;
        copia.dados = malloc(v->tamanho * sizeof(Livro));
        if (!copia.dados) { //proteção caso erro ao alocar memoria
          printf("Erro ao alocar memoria.\n");
          press_any_key_to_continue();
          return;
        }
        memcpy(copia.dados, v->dados, v->tamanho * sizeof(Livro));
        copia.capacidade = v->tamanho;
        vetor_ordenar_por_titulo(&copia); //função que ordena por titulo no vetor dinamico temporario
        imprimir_cabecalho();//função para imprimir cabeçalho
        for (int i = 0; i < copia.tamanho; ++i) { //imprime para o usuario os livros
            imprimir_livro(&copia.dados[i]); //função de impressão
            printf("------------------------\n");
        }
        free(copia.dados); //memoria na heap é liberada
    } else if (opt == 'b' || opt == 'B') {
      // Criar cópia temporária para não mudar a ordem original
        VetorLivros copia = *v;
        copia.dados = malloc(v->tamanho * sizeof(Livro));
        if (!copia.dados) {//proteção caso erro ao alocar memoria
          printf("Erro ao alocar memoria.\n");
          press_any_key_to_continue();
          return;
        }
        memcpy(copia.dados, v->dados, v->tamanho * sizeof(Livro));
        copia.capacidade = v->tamanho;
        vetor_ordenar_por_ano(&copia);//função que ordena por ano no vetor dinamico temporario
        imprimir_cabecalho();//função para imprimir cabeçalho
        for (int i = 0; i < copia.tamanho; ++i) {//imprime para o usuario os livros
            imprimir_livro(&copia.dados[i]); //função de impressão
            printf("------------------------\n");
        }
        free(copia.dados);//memoria na heap é liberada
    } else {
        printf("Opcao invalida. Listando sem ordenacao.\n"); //erro caso a entrada seja diferente das opções
        imprimir_cabecalho();
        for (int i = 0; i < v->tamanho; ++i) {
            imprimir_livro(&v->dados[i]);
            printf("------------------------\n");
        }
    }
    press_any_key_to_continue();
}

//busca livros atraves da entrada do usuario, sendo por titulo, autor ou categoria, sem diferencia minuscula/maiuscula
static void buscar_livros(const VetorLivros *v) {
  if (v->tamanho == 0) { //Verifica se tem algum livro registrado
    printf("Nenhum livro cadastrado.\n");
    press_any_key_to_continue();
    return;
  }
  printf("\nBuscar por: (1) Titulo, (2) Autor, (3) Categoria\nEscolha: ");
  char opt = getchar();
  clear_input_buffer();
  char termo[100];
  int encontrado = 0; //usado para verificar se houve algum livro encontrado
  switch (opt) {
    //ambas as case lê a entrada o usuario, imprime o cabeçalho, usa a função comparador para verificar se há alguma correspondencia cada um com os respectivo topico
  case '1':
    printf("Digite parte do titulo: ");
    read_line(termo, sizeof(termo));
    imprimir_cabecalho();
    for (int i = 0; i < v->tamanho; ++i) {
      if (comparador_texto(v->dados[i].titulo, termo) == 1) {
        imprimir_livro(&v->dados[i]);
        printf("------------------------\n");
        encontrado = 1; //muda o status de encontrado
      }
    }
    break;
  case '2':
    printf("Digite parte do autor: ");
    read_line(termo, sizeof(termo));
    imprimir_cabecalho();
    for (int i = 0; i < v->tamanho; ++i) {
      if (comparador_texto(v->dados[i].autor, termo) == 1) {
        imprimir_livro(&v->dados[i]);
        printf("------------------------\n");
        encontrado = 1; //muda o status de encontrado
      }
    }
    break;
  case '3':
    printf("Digite parte da categoria: ");
    read_line(termo, sizeof(termo));
    imprimir_cabecalho();
    for (int i = 0; i < v->tamanho; ++i) {
      if (comparador_texto(v->dados[i].categoria, termo) == 1) {
        imprimir_livro(&v->dados[i]);
        printf("------------------------\n");
        encontrado = 1;//muda o status de encontrado
      }
    }
    break;
  default: //caso o usuario digite um caractere fora das opções
    printf("Opcao invalida.\n");
    press_any_key_to_continue();
    return;
  }
  if (!encontrado) { //encontrado não modificado
    printf("Nenhum livro encontrado com o termo informado.\n");
  }
  press_any_key_to_continue();
}

//pede um id ao usuario e remove caso encontre um livro com ese id no vetor dinamico
static void remover_livro(VetorLivros *v) {
  if (v->tamanho == 0) { //caso nenhum livro cadastrado
    printf("Nenhum livro cadastrado.\n");
    press_any_key_to_continue();
    return;
  }
  char buffer[32];
  printf("Digite o ID do livro a ser removido: ");
  read_line(buffer, sizeof(buffer)); //usa a função read_line para ler inteiros sem deixar \n
  // garante que o usuario apenas nao apertou enter e que todos os caracteres sao digitos ASCII do 0 ao 9
  if (!inteiro_valido(buffer)) {
    printf("ID invalido. Remocao abortado.\n");
    press_any_key_to_continue();
    return;
  }
  int id = atoi(buffer);
  if (vetor_remover_por_id(v, id)) { //função de remover o livro, tampa o "buraco" na heap deixado por ele, como tambem, retorna se foi um sucesso ou não
    printf("Livro removido com sucesso.\n");
  } else {
    printf("Livro com ID %d nao encontrado.\n", id);
  }
  press_any_key_to_continue();
}

//salva os dados e retorna ao usuario se foi sucesso ou falha
static void salvar_dados(const VetorLivros *v) {
  if (salvar_dados_texto(v, "livros.txt")) {
    printf("Dados salvos em livros.txt com sucesso.\n");
  } else {
    printf("Falha ao salvar dados.\n");
  }
  press_any_key_to_continue();
}

//carrega dados de arquivo .txt ou .dat, retorna ao usuario na tela se foi uma falha/sucesso
static void carregar_dados(VetorLivros *v){
  printf("Deseja carregar do arquivo .txt(1) ou .dat(2)?\n");
      char resp = getchar();
      clear_input_buffer();
      if (resp == '1') {
        //libera o vetor atual e reinicia para evitar duplicidade/vazamento
        vetor_destruir(v);
        vetor_inicializar(v); 
      if(carregar_dados_texto(v, "livros.txt")==1){ //carrega os dados no vetor e verifica se foi sucesso
        printf("Sucesso!\n");
      }
      else{
        printf("Falha!\n");
      }
      }
      else if (resp == '2'){
        //mesmo fluxo da anterior
        vetor_destruir(v); 
        vetor_inicializar(v); 
        if(carregar_dados_binario(v, "livros.dat")==1){
          printf("Sucesso!\n");
        }
        else{
        printf("Falha!\n");
        }
      }
      else{ //caso usuario digite alguma opção invalida
        printf("Opção digitada inválida\n");
      }
      press_any_key_to_continue();
}
