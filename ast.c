#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "ast.h"
#include "err_mathex.h"

Node_t *binop_new(Token value)
{
	Node_t *node = malloc(sizeof(Node_t));
    node->binary_op.value = value;
	node->binary_op.left = NULL;
	node->binary_op.right = NULL;
	return node;
}

Node_t *unary_new(Token value)
{
	Node_t *node = malloc(sizeof(Node_t));
	node->unary_op.value = value;
	node->unary_op.left = NULL;
	return node;
}

Node_t *literal_new(Token value)
{
	Node_t *node = malloc(sizeof(Node_t));
	node->literal.value = value;
	return node;
}

TreeNode_t *tree_node_new(NodeTag_t tag, Token value)
{
	TreeNode_t *node = malloc(sizeof(TreeNode_t));
	node->tag = tag;

	switch (tag) {
	case BinaryOp:
		node->node = binop_new(value);
		break;
	case UnaryOp:
		node->node = unary_new(value);
		break;
	case Literal:
		node->node = literal_new(value);
		break;
	default:
		node->node = NULL;
	}
	
	return node;
}

int math_eval(int a, char *op, int b)
{
	int result = 0;
	if (strcmp(op, "+") == 0) {
		result = a + b;
	} else if (strcmp(op, "-") == 0) {
		result = a - b;
	} else if (strcmp(op, "*") == 0) {
		result = a * b;
	} else {
		if (b == 0) {
			mathex_err_errno = MATHEX_ERR_DIV_BY_ZERO;
			return 0;
		}
		result = a / b;
	}

	return result;
}

int ast_eval_helper(TreeNode_t *node)
{
	if (node == NULL) return 0;

	int result = 0;
	if (node->tag == BinaryOp) {
	    Binary_Op_t bin_node = node->node->binary_op;
		char *op = bin_node.value.value;

		int left = ast_eval_helper(bin_node.left);
		int right = ast_eval_helper(bin_node.right);

		result = math_eval(left, op, right);
		if (result == 0 && mathex_err_errno == MATHEX_ERR_DIV_BY_ZERO) {
			return 0;	
		}
	} else if (node->tag == UnaryOp) {
		Unary_Op_t unary_node = node->node->unary_op;

		int left_expr_eval = ast_eval_helper(unary_node.left);

		result = -left_expr_eval;
	} else if (node->tag == Literal) {
		Literal_t literal = node->node->literal;
		int value = atoi(literal.value.value);
		result = value;
	}
	
	return result;
}

int ast_eval(TreeNode_t *node)
{
	if (node == NULL) return 0;

	int result = 0;
	if (node->tag == BinaryOp) {
	    Binary_Op_t bin_node = node->node->binary_op;
		char *op = bin_node.value.value;

		int left_expr_eval = ast_eval_helper(bin_node.left);
		int right_expr_eval = ast_eval_helper(bin_node.right);
		
	    result =  math_eval(left_expr_eval, op, right_expr_eval);
		if (result == 0 && mathex_err_errno == MATHEX_ERR_DIV_BY_ZERO) {
			return 0;	
		}
				
	} else if (node->tag == UnaryOp) {
		Unary_Op_t unary_node = node->node->unary_op;

		int left_expr_eval = ast_eval_helper(unary_node.left);

		result = -left_expr_eval;
	} else if (node->tag == Literal) {
		Literal_t literal = node->node->literal;
		int value = atoi(literal.value.value);
		result = value;
	}

	return result;
}

// Traverse in post order
void ast_free(TreeNode_t *node)
{
	if (node == NULL) return;

	if (node->tag == BinaryOp) {
		if (node->node->binary_op.left != NULL) {
			ast_free(node->node->binary_op.left);
		}

		if (node->node->binary_op.right != NULL) {
			ast_free(node->node->binary_op.right);
		}

		token_free(&node->node->binary_op.value);
		free(node->node);
		free(node);
	} else if (node->tag == UnaryOp) {
		if (node->node->unary_op.left != NULL) {
			ast_free(node->node->unary_op.left);
		}
		token_free(&node->node->unary_op.value);
		free(node->node);
		free(node);
	} else if (node->tag == Literal) {
		token_free(&node->node->literal.value);
		free(node->node);
		free(node);
	}
}

void ast_dump(TreeNode_t *node)
{
	static int depth = 0;
	
	if (node == NULL) return;

	for (int i = 0; i < depth; ++i) {
		printf(" ");
	}
	printf("|> ");
	
	if (node->tag == BinaryOp) {
		dump_token(node->node->binary_op.value);
		if (node->node->binary_op.left != NULL) {
			depth++;
		    ast_dump(node->node->binary_op.left);
		}

		if (node->node->binary_op.right != NULL) {
		    ast_dump(node->node->binary_op.right);
			depth--;
		}
	} else if (node->tag == UnaryOp) {
		dump_token(node->node->unary_op.value);		
		if (node->node->unary_op.left != NULL) {
			depth++;
		    ast_dump(node->node->unary_op.left);
			depth--;
		}
	} else if (node->tag == Literal) {
		dump_token(node->node->literal.value);
	}	
}
