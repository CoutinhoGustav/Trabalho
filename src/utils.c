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
  while ((c = getchar()) != '\n' && c != EOF) {
  }
}

void press_any_key_to_continue(void) {
  printf("\nPressione Enter para continuar...");
  getchar();
}

void read_line(char *buffer, int size) {
  if (fgets(buffer, size, stdin) != NULL) {
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
      buffer[len - 1] = '\0';
    } else {
      // discard remaining characters
      clear_input_buffer();
    }
  }
}

int comparador_texto(const char *text, const char *termo){
  char min_text[256], min_termo[256];
  int i;
  for(i=0; text[i]!='\0' && i < 255; i++){
    min_text[i] = (char)tolower((unsigned char)text[i]);
  }
  min_text[i] = '\0';
  for(i=0; termo[i]!='\0' && i < 255; i++){
    min_termo[i] = (char)tolower((unsigned char)termo[i]);
  }
  min_termo[i] = '\0';
  if(strstr(min_text, min_termo) != NULL){
    return 1;
  }
  return 0;
}