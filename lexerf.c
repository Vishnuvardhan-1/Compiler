#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
  BEGINNING,
  INT,
  KEYWORD,
  SEPARATOR,
  OPERATOR,
  IDENTIFIER,
  STRING,
  COMP,
  END_OF_TOKENS,
} TokenType;

typedef struct {
  TokenType type;
  char *value;
  size_t line_num;
} Token;

size_t line_number = 1;

void print_token(Token token){
  printf("TOKEN VALUE: ");
  printf("'");
  for(int i = 0; token.value[i] != '\0'; i++){
    printf("%c", token.value[i]);
  }
  printf("'");
  printf("\nline number: %zu", token.line_num);

  switch(token.type){
    case INT:
      printf(" TOKEN TYPE: INT\n");
      break;
    case KEYWORD:
      printf(" TOKEN TYPE: KEYWORD\n");
      break;
    case SEPARATOR:
      printf(" TOKEN TYPE: SEPARATOR\n");
      break;
    case OPERATOR:
      printf(" TOKEN TYPE: OPERATOR\n");
      break;
    case IDENTIFIER:
      printf(" TOKEN TYPE: IDENTIFIER\n");
      break;
    case STRING:
      printf(" TOKEN TYPE: STRING\n");
      break;
    case COMP:
      printf(" TOKEN TYPE: COMPARATOR\n");
      break;
    case END_OF_TOKENS:
      printf(" END OF TOKENS\n");
      break;
    case BEGINNING:
      printf("BEGINNING\n");
      break;
  }
}

Token *generate_number(char *current, int *current_index){
  Token *token = malloc(sizeof(Token));
  token->line_num = malloc(sizeof(size_t));
  token->line_num = line_number;
  token->type = INT;
  char *value = malloc(sizeof(char) * 8);
  int value_index = 0;
  while(isdigit(current[*current_index]) && current[*current_index] != '\0'){
    if(!isdigit(current[*current_index])){
      break;
    }
    value[value_index] = current[*current_index];
    value_index++;
    *current_index += 1;
  }
  value[value_index] = '\0';
  token->value = value;
  return token;
}

Token *generate_keyword_or_identifier(char *current, int *current_index){
  Token *token = malloc(sizeof(Token));
  token->line_num = malloc(sizeof(size_t));
  token->line_num = line_number;
  char *keyword = malloc(sizeof(char) * 8);
  int keyword_index = 0;
  while(isalpha(current[*current_index]) && current[*current_index] != '\0'){
    keyword[keyword_index] = current[*current_index];
    keyword_index++;
    *current_index += 1;
  }
  keyword[keyword_index] = '\0';
  if(strcmp(keyword, "exit") == 0){
    token->type = KEYWORD;
    token->value = "EXIT";
  } else if(strcmp(keyword, "int") == 0){
    token->type = KEYWORD;
    token->value = "INT";
  } else if(strcmp(keyword, "if") == 0){
    token->type = KEYWORD;
    token->value = "IF";
  } else if(strcmp(keyword, "while") == 0){
    token->type = KEYWORD;
    token->value = "WHILE";
  } else if(strcmp(keyword, "for") == 0){
    token->type = KEYWORD;
    token->value = "FOR";
  } else if(strcmp(keyword, "write") == 0){
    token->type = KEYWORD;
    token->value = "WRITE";
  } else if(strcmp(keyword, "func") == 0){
    token->type = KEYWORD;
    token->value = "FUNC";
  } else if(strcmp(keyword, "return") == 0){
    token->type = KEYWORD;
    token->value = "RETURN";
  } else if(strcmp(keyword, "eq") == 0){
    token->type = COMP;
    token->value = "EQ";
  } else if(strcmp(keyword, "neq") == 0){
    token->type = COMP;
    token->value = "NEQ";
  } else if(strcmp(keyword, "less") == 0){
    token->type = COMP;
    token->value = "LESS";
  } else if(strcmp(keyword, "greater") == 0){
    token->type = COMP;
    token->value = "GREATER";
  } else {
    token->type = IDENTIFIER;
    token->value = keyword;
  }
  return token;
}

Token *generate_string_token(char *current, int *current_index){
  Token *token = malloc(sizeof(Token));
  token->line_num = malloc(sizeof(size_t));
  token->line_num = line_number;
  char *value = malloc(sizeof(char) * 64);
  int value_index = 0;
  *current_index += 1;
  while(current[*current_index] != '"'){
    value[value_index] = current[*current_index];
    value_index++;
    *current_index += 1;
  }
  value[value_index] = '\0';
  token->type = STRING;
  token->value = value;
  return token;
}

Token *generate_separator_or_operator(char *current, int *current_index, TokenType type){
  Token *token = malloc(sizeof(Token));
  token->value = malloc(sizeof(char) * 2);
  token->value[0] = current[*current_index];
  token->value[1] = '\0';
  token->line_num = malloc(sizeof(size_t));
  token->line_num = line_number;
  token->type = type;
  return token;
}

size_t tokens_index;

Token *lexer(FILE *file){
  int length;
  char *current = 0;

  fseek(file, 0, SEEK_END);
  length = ftell(file);
  fseek(file, 0, SEEK_SET);

  current = malloc(sizeof(char) * length);
  fread(current, 1, length, file);

  fclose(file);

  current[length] = '\0';
  int current_index = 0;

  int number_of_tokens = 12;
  int tokens_size = 0;
  Token *tokens = malloc(sizeof(Token) * number_of_tokens);
  tokens_index = 0;

  while(current[current_index] != '\0'){
    Token *token = malloc(sizeof(Token));
    tokens_size++;
    if(tokens_size > number_of_tokens){
      number_of_tokens *= 1.5;
      tokens = realloc(tokens, sizeof(Token) * number_of_tokens);
    }
    if(current[current_index] == ';'){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == ','){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '('){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == ')'){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '{'){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '}'){
      token = generate_separator_or_operator(current, &current_index, SEPARATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '='){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '+'){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '-'){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '*'){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '/'){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '%'){
      token = generate_separator_or_operator(current, &current_index, OPERATOR);
      tokens[tokens_index] = *token;
      tokens_index++;
    } else if(current[current_index] == '"'){
      token = generate_string_token(current, &current_index);
      tokens[tokens_index] = *token;
      tokens_index++;
    }else if(isdigit(current[current_index])){
      token = generate_number(current, &current_index); 
      tokens[tokens_index] = *token;
      tokens_index++;
      current_index--;
    } else if(isalpha(current[current_index])){
      token = generate_keyword_or_identifier(current, &current_index);
      tokens[tokens_index] = *token;
      tokens_index++;
      current_index--;
    } else if(current[current_index] == '\n'){
      line_number += 1;
    } 
    free(token);
    current_index++;
  }
  tokens[tokens_index].value = '\0';
  tokens[tokens_index].type = END_OF_TOKENS;
  return tokens;
}

int count_tokens(Token *tokens) {
  int count = 0;
  for (int i = 0; tokens[i].type != END_OF_TOKENS; i++) {
    count++;
  }
  return count;
}

int count_lexemes(Token *tokens) {
  int unique_count = 0;
  int max_tokens = count_tokens(tokens);
  
  // Create array to track unique lexeme values
  char **unique_lexemes = malloc(sizeof(char *) * (max_tokens + 1));
  
  for (int i = 0; tokens[i].type != END_OF_TOKENS; i++) {
    int found = 0;
    // Check if this lexeme value is already in our unique list
    for (int j = 0; j < unique_count; j++) {
      if (strcmp(tokens[i].value, unique_lexemes[j]) == 0) {
        found = 1;
        break;
      }
    }
    // If not found, add it to the unique list
    if (!found) {
      unique_lexemes[unique_count] = tokens[i].value;
      unique_count++;
    }
  }
  
  free(unique_lexemes);
  return unique_count;
}

void print_token_stats(Token *tokens) {
  int token_count = count_tokens(tokens);
  int lexeme_count = count_lexemes(tokens);
  
  printf("\n========== TOKEN STATISTICS ==========\n");
  printf("Total number of tokens: %d\n", token_count);
  printf("Total number of unique lexemes: %d\n", lexeme_count);
  printf("=======================================\n\n");
}

void print_all_tokens(Token *tokens) {
  printf("\n========== ALL TOKENS ==========\n");
  for(int i = 0; tokens[i].type != END_OF_TOKENS; i++){
    printf("Token %d: ", i);
    print_token(tokens[i]);
  }
  printf("================================\n\n");
}

void print_all_lexemes(Token *tokens) {
  int unique_count = 0;
  int max_tokens = count_tokens(tokens);
  
  // Create array to track unique lexeme values
  char **unique_lexemes = malloc(sizeof(char *) * (max_tokens + 1));
  
  for (int i = 0; tokens[i].type != END_OF_TOKENS; i++) {
    int found = 0;
    // Check if this lexeme value is already in our unique list
    for (int j = 0; j < unique_count; j++) {
      if (strcmp(tokens[i].value, unique_lexemes[j]) == 0) {
        found = 1;
        break;
      }
    }
    // If not found, add it to the unique list
    if (!found) {
      unique_lexemes[unique_count] = tokens[i].value;
      unique_count++;
    }
  }
  
  printf("\n========== ALL UNIQUE LEXEMES ==========\n");
  for(int i = 0; i < unique_count; i++){
    printf("Lexeme %d: %s\n", i, unique_lexemes[i]);
  }
  printf("========================================\n\n");
  
  free(unique_lexemes);
}

// File-based versions for outputting to files
void print_token_stats_file(Token *tokens, FILE *output) {
  int token_count = count_tokens(tokens);
  int lexeme_count = count_lexemes(tokens);
  
  fprintf(output, "\n========== TOKEN STATISTICS ==========\n");
  fprintf(output, "Total number of tokens: %d\n", token_count);
  fprintf(output, "Total number of unique lexemes: %d\n", lexeme_count);
  fprintf(output, "=======================================\n\n");
}

void print_all_tokens_file(Token *tokens, FILE *output) {
  fprintf(output, "\n========== ALL TOKENS ==========\n");
  for(int i = 0; tokens[i].type != END_OF_TOKENS; i++){
    fprintf(output, "Token %d: TOKEN VALUE: '%s'\n", i, tokens[i].value);
    fprintf(output, "line number: %zu TOKEN TYPE: ", tokens[i].line_num);
    
    // Print token type
    switch(tokens[i].type){
      case KEYWORD: fprintf(output, "KEYWORD"); break;
      case IDENTIFIER: fprintf(output, "IDENTIFIER"); break;
      case INT: fprintf(output, "INT"); break;
      case STRING: fprintf(output, "STRING"); break;
      case OPERATOR: fprintf(output, "OPERATOR"); break;
      case SEPARATOR: fprintf(output, "SEPARATOR"); break;
      case COMP: fprintf(output, "COMPARATOR"); break;
      default: fprintf(output, "UNKNOWN"); break;
    }
    fprintf(output, "\n");
  }
  fprintf(output, "================================\n\n");
}

void print_all_lexemes_file(Token *tokens, FILE *output) {
  int unique_count = 0;
  int max_tokens = count_tokens(tokens);
  
  // Create array to track unique lexeme values
  char **unique_lexemes = malloc(sizeof(char *) * (max_tokens + 1));
  
  for (int i = 0; tokens[i].type != END_OF_TOKENS; i++) {
    int found = 0;
    // Check if this lexeme value is already in our unique list
    for (int j = 0; j < unique_count; j++) {
      if (strcmp(tokens[i].value, unique_lexemes[j]) == 0) {
        found = 1;
        break;
      }
    }
    // If not found, add it to the unique list
    if (!found) {
      unique_lexemes[unique_count] = tokens[i].value;
      unique_count++;
    }
  }
  
  fprintf(output, "\n========== ALL UNIQUE LEXEMES ==========\n");
  for(int i = 0; i < unique_count; i++){
    fprintf(output, "Lexeme %d: %s\n", i, unique_lexemes[i]);
  }
  fprintf(output, "========================================\n\n");
  
  free(unique_lexemes);
}


