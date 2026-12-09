// include/arquivo.h
#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "vetor.h"

// Funções para salvar e carregar dados

//txt
/**
* @brief Salva os livros do vetor em formato de texto em um arquivo txt, separando os campos por "|"
* @param v Ponteiro constante para o vetor de livros já inicializado que vai ser salvo
* @param nome_arquivo Ponteiro constante caminho/nome do arquivo de saida
* @return retorna 0 em caso de erro e 1 caso sucesso
*/
int salvar_dados_texto(const VetorLivros *v, const char *nome_arquivo);
/**
* @brief Carrega os livros do arquivo de um arquivo txt e carrega no vetor de livros
* @param v Ponteiro para vetor de livros já inicializado onde será armazenado os dados carregados
* @param nome_arquivo Ponteiro constante caminho/nome do arquivo de entrada  
* @return retorna 0 em caso de erro e 1 caso sucesso
*/
int carregar_dados_texto(VetorLivros *v, const char *nome_arquivo);

//binario
/**
* @brief Salva os livros do vetor em um arquivo binario
* @param v Ponteiro constante para o vetor de livros já inicializado que vai ser salvo
* @param nome_arquivo Ponteiro constante caminho/nome do arquivo de saida 
* @return retorna 0 em caso de erro e 1 caso sucesso
*/
int salvar_dados_binario(const VetorLivros *v, const char *nome_arquivo);
/**
* @brief Carrega os livros do arquivo de um arquivo binario e carrega no vetor de livros
* @param v Ponteiro para vetor de livros já inicializado onde será armazenado os dados carregados
* @param nome_arquivo Ponteiro constante caminho/nome do arquivo de entrada 
* @return retorna 0 em caso de erro e 1 caso sucesso
*/
int carregar_dados_binario(VetorLivros *v, const char *nome_arquivo);

#endif // ARQUIVO_H
