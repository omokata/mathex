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

union Node {
	struct UnOp {
		Token value;
	    TreeNode_t *left;
	} unary_op;

	struct BinOp {
		Token value;
	    TreeNode_t *left;
	    TreeNode_t *right;
	} binary_op;

	struct Literal {
		Token value;
	} literal;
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

/* Node *node_new(Token value); */

/* int ast_eval(Node *node); */
void ast_free(TreeNode_t *node);
void ast_dump(TreeNode_t *node);

#endif // AST_H_
