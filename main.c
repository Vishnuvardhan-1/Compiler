#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "lexerf.h"
#include "parserf.h"
#include "codegeneratorf.h"

int main(int argc, char *argv[]){
  if(argc < 2 || argc > 4){
    printf("Usage: %s <filename.unn> [output_name] [phases_output]\n", argv[0]);
    printf("Example 1: %s examples/fizzbuzz.unn\n", argv[0]);
    printf("Example 2: %s examples/fizzbuzz.unn fizzbuzz_out\n", argv[0]);
    printf("Example 3: %s examples/fizzbuzz.unn fizzbuzz_out fizzbuzz_phases\n", argv[0]);
    exit(1);
  }
  
  // Generate output filename from input filename or use provided name
  char *output_filename = malloc(sizeof(char) * 256);
  char *phases_filename = malloc(sizeof(char) * 256);
  
  if(argc >= 3){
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
  
  // Generate phases output filename
  if(argc == 4){
    // User provided phases output name
    strcpy(phases_filename, argv[3]);
    strcat(phases_filename, ".txt");
  } else if(argc >= 3){
    // Auto-generate from output name
    strcpy(phases_filename, argv[2]);
    strcat(phases_filename, "_phases.txt");
  } else {
    // Auto-generate from input filename
    strcpy(phases_filename, argv[1]);
    char *dot = strrchr(phases_filename, '.');
    if(dot && strcmp(dot, ".unn") == 0){
      strcpy(dot, "_phases.txt");
    } else {
      strcat(phases_filename, "_phases.txt");
    }
  }

  FILE *file;
  file = fopen(argv[1], "r");

  if(!file){
    printf("ERROR: File not found\n");
    exit(1);
  }
  Token *tokens = lexer(file);

  // Open phases output file
  FILE *phases_file = fopen(phases_filename, "w");
  if(!phases_file){
    printf("ERROR: Could not open phases output file\n");
    exit(1);
  }

  // Write phases to file
  print_token_stats_file(tokens, phases_file);
  print_all_tokens_file(tokens, phases_file);
  print_all_lexemes_file(tokens, phases_file);
  fflush(phases_file);
  
  // Also print to console
  print_token_stats(tokens);
  print_all_tokens(tokens);
  print_all_lexemes(tokens);
  
  printf("\n[DEBUG] Starting parser...\n");
  fflush(stdout);
  
  Node *test = parser(tokens);
  
  printf("[DEBUG] Parser completed, printing AST...\n");
  fflush(stdout);
  
  // Write AST to file
  print_ast_tree_file(test, phases_file);
  // Also print to console
  print_ast_tree(test);
  
  printf("[DEBUG] AST printed, generating code...\n");
  fflush(stdout);
  
  fclose(phases_file);
  
  generate_code(test, output_filename);
  
  printf("\n========== COMPILATION SUCCESS ==========\n");
  printf("Input:  %s\n", argv[1]);
  printf("Output: %s\n", output_filename);
  printf("Phases: %s\n", phases_filename);
  printf("=========================================\n\n");
  printf("To assemble and run on Linux/WSL:\n");
  printf("  nasm -f elf64 %s -o %s.o\n", output_filename, output_filename);
  printf("  gcc %s.o -o %s_program -lc -no-pie\n", output_filename, output_filename);
  printf("  ./%s_program\n\n", output_filename);
  
  free(output_filename);
  free(phases_filename);
  printf("FINISHED\n");
}
