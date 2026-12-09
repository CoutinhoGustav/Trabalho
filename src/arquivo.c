// src/arquivo.c
#include "arquivo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//texto
// Salva os livros em formato texto: um livro por linha, campos separados por '|'
int salvar_dados_texto(const VetorLivros *v, const char *nome_arquivo) {
    if (v == NULL || nome_arquivo == NULL) {
        return 0;
    }
    
    FILE *fp = fopen(nome_arquivo, "w");
    if (!fp) { //Proteção para caso não abra o arquivo
        perror("Erro ao abrir arquivo para escrita");
        return 0;
    }
    //Pecorre todos os livros, salva o endereço do livro em l e printa em um arquivo txt
    for (int i = 0; i < v->tamanho; ++i) {
        const Livro *l = &v->dados[i]; 
        fprintf(fp, "%d|%s|%s|%d|%s\n", l->id, l->titulo, l->autor, l->ano, l->categoria);
    }
    fclose(fp);
    return 1;
}

// Carrega livros a partir de arquivo texto. Se o vetor ainda não foi inicializado, assume já inicializado.
int carregar_dados_texto(VetorLivros *v, const char *nome_arquivo) {
    if (v == NULL || nome_arquivo == NULL) {
        return 0;
    }
    
    FILE *fp = fopen(nome_arquivo, "r");
    if (!fp) {
        // arquivo pode não existir ainda, não é erro fatal
        return 0;
    }
    char linha[512];
    while (fgets(linha, sizeof(linha), fp)) {
        Livro l;
        // Remove '\n'
        linha[strcspn(linha, "\n")] = '\0';

        // separa os campos delimitador por "|", primeira usa linha e as demais usam NULL
        char *token = strtok(linha, "|");
        if (!token) continue;
        l.id = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        //copia com limite de tamanho e garante '\0' no fim para evitar estouro
        strncpy(l.titulo, token, sizeof(l.titulo) - 1);
        l.titulo[sizeof(l.titulo) - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(l.autor, token, sizeof(l.autor) - 1);
        l.autor[sizeof(l.autor) - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        l.ano = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(l.categoria, token, sizeof(l.categoria) - 1);
        l.categoria[sizeof(l.categoria) - 1] = '\0';

        vetor_adicionar(v, &l);
    }
    fclose(fp);
    return 1;
}


//binario
// Salva os livros em formato binario, gravando primeiro a contagem
int salvar_dados_binario(const VetorLivros *v, const char *nome_arquivo){
    if (v == NULL || nome_arquivo == NULL) {
        return 0;
    }
    
    FILE *fp = fopen(nome_arquivo, "wb");
    if (!fp) { //Proteção para caso não abra o arquivo
        perror("Erro ao abrir arquivo para escrita");
        return 0;
    }
    fwrite(&v->tamanho, sizeof(int), 1, fp); //gravação da quantidade de livros
    if(v->tamanho>0){
        fwrite(v->dados, sizeof(Livro), v->tamanho, fp); //grava a struct com tamanho fixo sizeof(livro) cada um
    }
    fclose(fp);
    return 1;
}

// Carrega livros a partir de arquivo binario. Lendo primeiro a quantidade de livros
int carregar_dados_binario(VetorLivros *v, const char *nome_arquivo){
    if (v == NULL || nome_arquivo == NULL) {
        return 0;
    }
    
    FILE *fp = fopen(nome_arquivo, "rb");
    if (!fp) {
        // arquivo pode não existir ainda, não é erro fatal
        return 0;
    }
    int qtd = 0;
    fread(&qtd, sizeof(int), 1, fp); //coloca em qtd a quandtidade de livros
    if(qtd <= 0){
        fclose(fp);
        return 0;
    }
    int i;
    for(i=0; i<qtd; i++){ //Lê os bloquinhos de binario armazenando cada um na struct
        Livro l;
        if(fread(&l, sizeof(Livro), 1, fp)!=1){
            fclose(fp);
            return 0;
        }
        vetor_adicionar(v, &l);
    }

    fclose(fp);
    return 1;
}
    


