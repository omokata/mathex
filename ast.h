#ifndef AST_H_
#define AST_H_

#include "lexer.h"

typedef struct TreeNode TreeNode_t;
typedef union Node Node_t;

typedef enum NodeTag {
	BinaryOp,
	UnaryOp,
	Literal
} NodeTag_t;

typedef struct UnOp Unary_Op_t;
typedef struct BinOp Binary_Op_t;
typedef struct Literal Literal_t;

struct UnOp {
	Token value;
	TreeNode_t *left;
};

struct BinOp {
	Token value;
	TreeNode_t *left;
	TreeNode_t *right;
};

struct Literal {
	Token value;
};

union Node {
	Unary_Op_t unary_op;
	Binary_Op_t binary_op;
	Literal_t literal;
};

struct TreeNode {
	Node_t *node;
	NodeTag_t tag;
};

TreeNode_t *tree_node_new(NodeTag_t tag, Token value);

typedef struct AST {
	TreeNode_t *tree_node;
} AST_t;

AST_t ast_new();

int ast_eval(TreeNode_t *node);
void ast_free(TreeNode_t *node);
void ast_dump(TreeNode_t *node);

#endif // AST_H_
