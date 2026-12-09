/*
 * vetor.h
 * ------
 * Interface do módulo responsável por gerenciar o vetor dinâmico de
 * objetos do tipo Livro. Ele abstrai a alocação, redimensionamento,
 * inserção, remoção e ordenação dos livros.
 */
// include/vetor.h
#ifndef VETOR_H
#define VETOR_H

#include "livro.h"

/*
 * Estrutura que representa o vetor dinâmico de livros.
 * 'dados' aponta para o array alocado dinamicamente.
 * 'tamanho' indica quantos livros estão atualmente armazenados.
 * 'capacidade' indica o número máximo de livros que podem ser
 *   armazenados antes de redimensionar.
 */
// Estrutura do vetor dinâmico de livros
typedef struct {
    Livro *dados; // ponteiro para array de livros
    int tamanho; // número de elementos atuais
    int capacidade; // capacidade alocada
} VetorLivros;

/* Funções públicas do módulo vetor */
// Funções para manipular o vetor
/**
* @brief Inicializa o vetor com capacidade inicial e tamanho zero
* @param v Ponteiro que recebe a localização da estrutura dos vetor do livros salvos.
* @return Não retorna nada.
*/
void vetor_inicializar(VetorLivros *v);
/**
* @brief Libera a memória alocada pelo vetor
* @param v Ponteiro que recebe a localização da estrutura dos vetor do livros salvos.
* @return Não retorna nada.
*/
void vetor_destruir(VetorLivros *v);
/**
* @brief Adiciona um Livro ao vetor; redimensiona se necessário 
* @param v Ponteiro recebe a localização da estruct dos livros salvos.
* @param l Ponteiro constante recebe a entrada do usuario
* @return retorna 0 em caso de erro e 1 em caso de sucesso.
*/
int vetor_adicionar(VetorLivros *v, const Livro *l);
/**
* @brief Remove o Livro com o ID especificado e reorganiza o vetor
* @param v Ponteiro recebe a localização da estruct dos livros salvos.
* @param id recebe a entrada id do usuario do livro a ser removido
* @return retorna 0 caso não encontre o livro ou erro e 1 em caso de sucesso.
*/
int vetor_remover_por_id(VetorLivros *v, int id);
/**
* @brief Ordena o vetor de livros por título (ordem alfabética)
* @param v Ponteiro recebe a localização da estruct dos livros salvos.
* @return Nada.
*/
void vetor_ordenar_por_titulo(VetorLivros *v);
/**
* @brief Ordena o vetor de livros por ano (crescente) 
* @param v Ponteiro recebe a localização da estruct dos livros salvos.
* @return Nada.
*/
void vetor_ordenar_por_ano(VetorLivros *v);

/**
* @brief Imprime um tipo de relatorio(Quantidade total de livros, por categoria e o livro mais antigo com o mais novo) dependendo de qual o usuario escolher.
* @param v Ponteiro constante que recebe a localização dos livros salvos.
* @return Não retorna nada.
*/
void vetor_relatorio(const VetorLivros *v);

#endif // VETOR_H
