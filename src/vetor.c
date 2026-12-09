// src/vetor.c
#include "vetor.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VETOR_CAPACIDADE_INICIAL 10

void vetor_inicializar(VetorLivros *v) {
    //alocação dinamica e proteção contra falha
    v->dados = (Livro *)malloc(VETOR_CAPACIDADE_INICIAL * sizeof(Livro));
    if (!v->dados) {
        fprintf(stderr, "Erro ao alocar memória para o vetor de livros.\n");
        exit(EXIT_FAILURE);
    }
    v->tamanho = 0;
    v->capacidade = VETOR_CAPACIDADE_INICIAL;
}

void vetor_destruir(VetorLivros *v) {
    //verifica se o vetor já não está vazio antes de chamar o free
    if (v->dados) {
        free(v->dados);
        v->dados = NULL;
    }
    v->tamanho = 0;
    v->capacidade = 0;
}

//Redimensiona dobrando o do vetor na heap usando ponteiro dinamico, retornando 1 em caso de sucesso
static int vetor_redimensionar(VetorLivros *v) {
    int nova_capacidade = v->capacidade * 2;
    Livro *novo = (Livro *)realloc(v->dados, nova_capacidade * sizeof(Livro));
    //proteção contra erro, avisa o usuario e retorna 0 em caso de erro
    if (!novo) {
        fprintf(stderr, "Erro ao realocar memória para o vetor de livros.\n");
        return 0;
    }
    v->dados = novo;
    v->capacidade = nova_capacidade;
    return 1;
}

int vetor_adicionar(VetorLivros *v, const Livro *l) {
    //Evita acesso a ponteiro nulo
    if (v == NULL || l == NULL) {
        return 0;
    }
    //Dobra a capacidade do vetor se necessario, e retorna 0 em caso de falha
    if (v->tamanho >= v->capacidade) {
        if (!vetor_redimensionar(v)) {
            return 0; 
        }
    }
    v->dados[v->tamanho] = *l; // cópia direta
    v->tamanho++;
    return 1; 
}

int vetor_remover_por_id(VetorLivros *v, int id) {
    //Proteção para não acessar um ponteiro nulo ou fazermos uma busca em um vetor vazio
    if (v == NULL || v->tamanho <= 0) {
        return 0;
    }
    int indice = -1;
    //laço passa por todos os itens comparando o id salvo com o id vindo do usuario, ao encontrar iguais salva em indice qual é
    for (int i = 0; i < v->tamanho; ++i) { 
        if (v->dados[i].id == id) {
            indice = i;
            break;
        }
    }
    if (indice == -1) {
        return 0; // não encontrado
    }
    // move os elementos seguintes para fechar o espaço; limite v->tamanho - 1 evita ler i + 1 fora do vetor
    for (int i = indice; i < v->tamanho - 1; ++i) {
        v->dados[i] = v->dados[i + 1];
    }
    v->tamanho--;
    return 1; // sucesso
}

// Criterio de comparacao passado ao qsort para ordenar livros por titulo (A-Z)
static int comp_por_titulo(const void *a, const void *b) {
    const Livro *la = (const Livro *)a; //trata "a" como um ponteiro para livro
    const Livro *lb = (const Livro *)b; //trata "b" como um ponteiro para livro
    return strcmp(la->titulo, lb->titulo);
}
// Criterio de comparacao passado ao qsort para ordenar livros por ano (crescente)
static int comp_por_ano(const void *a, const void *b) {
    const Livro *la = (const Livro *)a;//trata "a" como um ponteiro para livro
    const Livro *lb = (const Livro *)b;//trata "b" como um ponteiro para livro
    return (la->ano - lb->ano);
}

void vetor_ordenar_por_titulo(VetorLivros *v) {
    //ordenação é feito por qsort, mas o criterio é por comp_por_titulo
    qsort(v->dados, v->tamanho, sizeof(Livro), comp_por_titulo);
}

void vetor_ordenar_por_ano(VetorLivros *v) {
    //ordenação é feito por qsort, mas o criterio é por comp_por_ano
    qsort(v->dados, v->tamanho, sizeof(Livro), comp_por_ano);
}

void vetor_relatorio(const VetorLivros *v){
    //Caso não tenha livros registrados ele encerra a função e retorna ao usuario que não tem livros registrados
    if (v->tamanho <=0){ 
        printf("Não há livros registrados\n");
        return;
    }
    printf("---Relatorios---\n");
    printf("1-Quantidade total de livros.\n");
    printf("2-Quantidade por categoria.\n");
    printf("3-Livro mais antigo e mais recente.\n");
    printf("-Qualquer outra opção levara ao menu inicial-\n");
    printf("Escolha uma opcao: \n");
    int opcao = getchar();
    clear_input_buffer();
    switch(opcao){ 
        case '1':{
            printf("Total de livros: %d\n", v->tamanho);
        break;
        }
        case '2':{
            int i;
            //Laço que controla o livro
            for(i =0; i< v->tamanho; i++){ 
                int contei =0, j;
                //Laço que verifica se a categoria foi contada
                for(j = 0; j<i; j++){  
                    if(strcmp(v->dados[j].categoria, v->dados[i].categoria) == 0){//caso contado atribui 1 ao contei encerra esse laço
                        contei = 1;
                        break;
                    }
                }
                //Caso contei seja 1 vai para o proximo livro
                if (contei == 1){ 
                    continue;
                }
                int k, contagem = 0;
                //passa por todos os livros verificando a categoria e comparando com a do livro atual i, adiciona +1 caso encontre  
                for(k = 0; k < v->tamanho; k++){
                    if(strcmp(v->dados[k].categoria, v->dados[i].categoria) == 0){ 
                        contagem++;
                    }
                }
                printf("Categoria %s, com %d\n", v->dados[i].categoria, contagem);
            }

        break;
        }

        case '3':{
            //para organizar consideramos o primeiro livro sempre o mais novo e o mais antigo, conforme o laço vai atuando, comparamos o atual i com o posterior, caso posterios seja menor/maior vamos usando esse como parametro.
            int livro_antigo = 0, livro_recente = 0, i;
            for(i=0; i<v->tamanho; i++){ 
                if(v->dados[i].ano < v->dados[livro_antigo].ano){
                    livro_antigo = i;
                }
                if(v->dados[i].ano > v->dados[livro_recente].ano){
                    livro_recente = i;
                }
            }
            printf("Livro mais antigo é %s (%d)\n", v->dados[livro_antigo].titulo, v->dados[livro_antigo].ano);
            printf("Livro mais novo é %s (%d)\n", v->dados[livro_recente].titulo, v->dados[livro_recente].ano); 
        break;
        }

        default:
            return;
    }
    return;
}