/*
 * utils.c
 * Implementação das funções auxiliares declaradas em utils.h.
 * Elas fornecem suporte básico para entrada/saída no console.
 */
// utils.c -
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void clear_input_buffer(void) {
  int c;
  while ((c = getchar()) != '\n' && c != EOF) {} // Limpa qualquer residuo que tenha ficado até o \n do enter ou EOF
}

void press_any_key_to_continue(void) {
  printf("\nPressione Enter para continuar...");
  //Espera uma entrada para continuar a execução
  getchar(); 
}

void read_line(char *buffer, int size) {
  if (fgets(buffer, size, stdin) != NULL) { //salva a entrada do usuario em buffer
    size_t len = strlen(buffer); 
    if (len > 0 && buffer[len - 1] == '\n') {// Verifica se a entrada estourou o tamanho
      buffer[len - 1] = '\0'; 
    } else {
      clear_input_buffer(); 
    }
  }
}

int comparador_texto(const char *text, const char *termo){
  char min_text[256], min_termo[256];
  int i;
  //Transformamos tanto o text quanto o term em minusculo para que a proucura do term dentro de text não retorne 0 mesmo contendo as mesmas letras
  for(i=0; text[i]!='\0' && i < 255; i++){ 
    min_text[i] = (char)tolower((unsigned char)text[i]);
  }
  min_text[i] = '\0';
  for(i=0; termo[i]!='\0' && i < 255; i++){
    min_termo[i] = (char)tolower((unsigned char)termo[i]);
  }
  min_termo[i] = '\0';
  if(strstr(min_text, min_termo) != NULL){ //Verifica de term tem dentro de text e retorna 1 caso encontre
    return 1;
  }
  return 0;
}