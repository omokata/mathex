#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "lexer.h"
#include "ast.h"

#define EXPR_STR_LEN 2048

void ast_eval(Node *node)
{
	ast_dump(node);
	ast_free(node);
}

Node *expr_parse2(char *expr, Node *node)
{
	static int paren_stack = 0;
	
	Token first = token_next(expr);
	Token op = {0};
	switch (first.tok_type) {
	case INT:
	    op = token_next(expr);
		if (op.tok_type == END) {
			node = node_new(first);
			return node;
		}
		if (op.tok_type == R_PAREN && paren_stack > 0) {
			paren_stack--;
			node = node_new(first);
			return node;
		}
		if (!is_token_op(op.tok_type)) {
			assert(!"TODO handle syntax error");
		}
		node = node_new(op);
		node->left = node_new(first);
		node->right = expr_parse2(expr, node->right);
		break;
	case L_PAREN:
		paren_stack++;
		Node *left_expr = NULL;
		left_expr = expr_parse2(expr, left_expr);

	    op = token_next(expr);
		if (op.tok_type == END) {
			return left_expr;
		}
		if (op.tok_type == R_PAREN && paren_stack > 0) {
			paren_stack--;
			return left_expr;
		}
		if (!is_token_op(op.tok_type)) {
			assert(!"TODO handle syntax error");
		}
		node = node_new(op);
		node->left = left_expr;
		node->right = expr_parse2(expr, node->right);
		break;
	case END:
		break;
	default:
		break;
	}

	return node;
}

// TODO: after parsing expression without parenthesis.
// And then when trying to parse expr with parenthesis the
// next prompt, it continuously print garbage
Node *expr_parse(char *expr, Node *node, char *err_msg)
{
	Token first = token_next(expr);
	if (first.tok_type == INT) {
		Token op = token_next(expr);
		// TODO: Feels like there's more cases to handle here
		// Gonna have to check if there's any
		if (op.tok_type == END || op.tok_type == R_PAREN) {
			node = node_new(first);
			return node;
		}
		node = node_new(op);
		Node *left = node_new(first);
		node->left = left;
		node->right = expr_parse(expr, node->right, err_msg);
	} else if (first.tok_type == L_PAREN) {
		Node *left = NULL;
		left = expr_parse(expr, left, err_msg);
		Token op = token_next(expr);
		if (op.tok_type == END || op.tok_type == R_PAREN) {
			if (node != NULL) {
				node->left = left;
				return node;
			} else {
				return left;
			}
		}
		node = node_new(op);
		node->left = left;
		node->right = expr_parse(expr, node->right, err_msg);
	} else if (first.tok_type == END || first.tok_type == R_PAREN) {
		return node;
	} else {
		strcpy(err_msg, "Syntax error!");
		return NULL;
	}

	return node;
}

int main(void)
{
	char expr_str[EXPR_STR_LEN];
	
    puts("Mathex v0.0.1");
	puts("Ctrl + C to exit");

	Node *root = NULL;

	char err_msg[64];
	while (1) {
		memset(err_msg, 0, 64); // reset error message
		fputs(">>> ", stdout);

		// TODO: Ctrl+D twice after typing something will result
		// in weird behavior when stopping (REPL Issue)
	    if (fgets(expr_str, EXPR_STR_LEN, stdin) == NULL) {
			break;
		}
		
		root = expr_parse2(expr_str, root);
		ast_eval(root);
	}
	printf("\n");
	return 0;
}
