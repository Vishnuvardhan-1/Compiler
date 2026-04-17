#ifndef LEXER_H_
#define LEXER_H_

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


void print_token(Token token);
Token *generate_number(char *current, int *current_index);
Token *generate_keyword(char *current, int *current_index);
Token *generate_separator_or_operator(char *current, int *current_index, TokenType type);
Token *lexer(FILE *file);
int count_tokens(Token *tokens);
int count_lexemes(Token *tokens);
void print_token_stats(Token *tokens);
void print_all_tokens(Token *tokens);
void print_all_lexemes(Token *tokens);
// File-based versions
void print_token_stats_file(Token *tokens, FILE *file);
void print_all_tokens_file(Token *tokens, FILE *file);
void print_all_lexemes_file(Token *tokens, FILE *file);

#endif
