#ifndef AST_H_
#define AST_H_

#include "lexer.h"

struct Node {
	Token value;
	struct Node *left;
	struct Node *right;
};

typedef struct Node Node;

Node *node_new(Token value);

int ast_eval(Node *node);
void ast_free(Node *node);
void ast_dump(Node *node);

#endif // AST_H_
