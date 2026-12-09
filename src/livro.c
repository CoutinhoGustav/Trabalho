// src/livro.c
#include "livro.h"
#include <stdio.h>
//Alinha as colunas com seus devidos titulos e separa do proximo conteudo a ser exibido
void imprimir_cabecalho(void) {
    printf("%-5s %-30s %-20s %-5s %-15s\n", "ID", "Titulo", "Autor", "Ano", "Categoria");
    printf("--------------------------------------------------------------------------------\n");
}

//Exibe o livro que o usuario escolheu, formatado e alinhado as devidas colunas.
void imprimir_livro(const Livro *l) {
  if (l == NULL) return;
  printf("%-5d %-30s %-20s %-5d %-15s\n",
         l->id, l->titulo, l->autor, l->ano, l->categoria);
}


