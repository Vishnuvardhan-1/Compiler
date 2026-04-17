#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "lexerf.h"
#include "parserf.h"
#include "codegeneratorf.h"

int main(int argc, char *argv[]){
  if(argc < 2 || argc > 3){
    printf("Usage: %s <filename.unn> [output_name]\n", argv[0]);
    printf("Example 1: %s examples/fizzbuzz.unn\n", argv[0]);
    printf("Example 2: %s examples/fizzbuzz.unn fizzbuzz_out\n", argv[0]);
    exit(1);
  }
  
  // Generate output filename from input filename or use provided name
  char *output_filename = malloc(sizeof(char) * 256);
  
  if(argc == 3){
    // User provided output name
    strcpy(output_filename, argv[2]);
    strcat(output_filename, ".asm");
  } else {
    // Auto-generate from input filename
    strcpy(output_filename, argv[1]);
    char *dot = strrchr(output_filename, '.');
    if(dot && strcmp(dot, ".unn") == 0){
      strcpy(dot, ".asm");
    } else {
      strcat(output_filename, ".asm");
    }
  }

  FILE *file;
  file = fopen(argv[1], "r");

  if(!file){
    printf("ERROR: File not found\n");
    exit(1);
  }
  Token *tokens = lexer(file);

  print_token_stats(tokens);
  print_all_tokens(tokens);
  print_all_lexemes(tokens);
  
  Node *test = parser(tokens);
  
  print_ast_tree(test);
  
  generate_code(test, output_filename);
  
  printf("\n========== COMPILATION SUCCESS ==========\n");
  printf("Input:  %s\n", argv[1]);
  printf("Output: %s\n", output_filename);
  printf("=========================================\n\n");
  
  FILE *assembly_file = fopen(output_filename, "r");
  if(!assembly_file){
    printf("ERROR: Could not open generated assembly file\n");
    exit(1);
  }
  char *nasm = malloc(sizeof(char) * 256);
  char *gcc = malloc(sizeof(char) * 256);
  char *obj_filename = malloc(sizeof(char) * 256);
  
  // Create .o filename from .asm filename
  strcpy(obj_filename, output_filename);
  char *asm_dot = strrchr(obj_filename, '.');
  if(asm_dot){
    strcpy(asm_dot, ".o");
  }
  
  sprintf(nasm, "nasm -f elf64 %s -o %s", output_filename, obj_filename);
  sprintf(gcc, "gcc %s -o %s -lc -no-pie", obj_filename, output_filename);
  system(nasm);
  system(gcc);
  
  free(obj_filename);
  printf("FINISHED\n");
}
