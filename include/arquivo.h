// include/arquivo.h
#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "vetor.h"

// Funções para salvar e carregar dados
//txt
int salvar_dados_texto(const VetorLivros *v, const char *nome_arquivo);
int carregar_dados_texto(VetorLivros *v, const char *nome_arquivo);
//binario
int salvar_dados_binario(const VetorLivros *v, const char *nome_arquivo);
int carregar_dados_binario(VetorLivros *v, const char *nome_arquivo);

#endif // ARQUIVO_H
