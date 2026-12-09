/*
 * utils.h
 * ---------
 * Declarações de funções auxiliares usadas em todo o projeto,
 * como limpeza de buffer, pausa para o usuário e leitura de
 * linhas contendo espaços. Essas utilidades facilitam a interação
 * via console e evitam código duplicado.
 */
// utils.h - funções auxiliares
#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

/**
 * @brief Limpa o buffer, jogando fora os caracteres até a quebra da linha
 * @return Nenhum
 */
void clear_input_buffer(void);

/**
 * @brief Envia uma mensagem ao usuario e espera enter.
 * @return Nenhum
 */
void press_any_key_to_continue(void);

/**
* @brief Salva a entrada do usuario em um campo e limpa o excedente.
* @param buffer é um ponteiro que recebe o endereço do local onde será salvo o campo.
* @param size Informa o tamanho do vetor.
* @return Não retorna nada.
*/
void read_line(char *buffer, int size);

/**
* @brief Compara a entrada do usuario com o texto/partes do texto salvo na memoria, não diferenciando maiuscula de minuscula.
* @param text somente leitura do texto na memoria
* @param termo somente leitura da entrada do usuario
* @return retorna 0 caso não seja encontrado o term dentro de text, retorna 1 caso contrario.
*/
int comparador_texto(const char *text, const char *termo);

#endif // UTILS_H
