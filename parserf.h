#ifndef PARSER_H_
#define PARSER_H_

typedef struct Node{
  char *value;
  TokenType type;
  struct Node *right;
  struct Node *left;
} Node;

Node *parser(Token *tokens);
void print_tree(Node *node, int indent, char *identifier);
void print_ast_tree(Node *root);
void print_tree_file(Node *node, int indent, char *identifier, FILE *output);
void print_ast_tree_file(Node *root, FILE *output);
Node *init_node(Node *node, char *value, TokenType type);
void print_error(char *error_type);

#endif
