/*
 * livro.h
 * ------
 * Declarações relacionadas ao tipo Livro e às funções de manipulação.
 * Este módulo contém a definição da estrutura que representa um livro
 * e protótipos auxiliares, como impressão e validação de IDs.
 */
// include/livro.h
#ifndef LIVRO_H
#define LIVRO_H


// Definição da estrutura Livro
/*
 * Estrutura que modela um livro da biblioteca.
 * Campos: id, título, autor, ano e categoria.
 */
typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} Livro;


/**
* @brief Imprime um cabeçalho alinhado com cada coluna
* @return Nenhum
*/
void imprimir_cabecalho(void);

/**
* @brief Exibe as informações sobre o livro, alinhando e formatado.
* @param l ponteiro somente para leitura, guarda qual livro sera exibido 
* @return Nenhum
*/
void imprimir_livro(const Livro *l);

#endif // LIVRO_H
