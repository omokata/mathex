#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "lexer.h"
#include "ast.h"

#define EXPR_STR_LEN 2048

void expr_eval(Node *node)
{
	ast_dump(node);

	int result = ast_eval(node);
	printf("%d\n", result);
	
	ast_free(node);
}

void expr_parse2(Lexer *lexer)
{
	Token tok = {0};
	while ((tok = token_scan(lexer)).tok_type != END) {
	    dump_token(tok);
		token_free(&tok);
	}
}

// TODO: Build a left associative tree. This is right associative tree which give a wrong behavior
// for operator like -, and /
/* Node *expr_parse(char *expr, Node *node) */
/* { */
/* 	static int paren_stack = 0; */
/* 	static int depth = 0; */

/* 	Token first = token_next(expr); */
/* 	Token op = {0}; */
/* 	switch (first.tok_type) { */
/* 	case INT: */
/* 		depth++; */
/* 	    op = token_next(expr); */
/* 		if (op.tok_type == END) { */
/* 			node = node_new(first); */
/* 			return node; */
/* 		} */
/* 		if (op.tok_type == R_PAREN && paren_stack > 0) { */
/* 			paren_stack--; */
/* 			node = node_new(first); */
/* 			return node; */
/* 		} */
/* 		if (!is_token_op(op.tok_type)) { */
/* 			assert(!"TODO handle syntax error"); */
/* 		} */
/* 		node = node_new(op); */
/* 		node->left = node_new(first); */
/* 		node->right = expr_parse(expr, node->right); */
/* 		break; */
/* 	case L_PAREN: */
/* 		depth++;		 */
/* 		paren_stack++; */
/* 		Node *left_expr = NULL; */
/* 		left_expr = expr_parse(expr, left_expr); */

/* 	    op = token_next(expr); */
/* 		if (op.tok_type == END) { */
/* 			return left_expr; */
/* 		} */
/* 		if (op.tok_type == R_PAREN && paren_stack > 0) { */
/* 			paren_stack--; */
/* 			return left_expr; */
/* 		} */
/* 		if (!is_token_op(op.tok_type)) { */
/* 			assert(!"TODO: handle syntax error"); */
/* 		} */
/* 		node = node_new(op); */
/* 		node->left = left_expr; */
/* 		node->right = expr_parse(expr, node->right); */
/* 		break; */
/* 	case END: */
/* 		if (depth > 0) { */
/* 			assert(!"TODO: handle syntax error"); */
/* 		} */
/* 		break; */
/* 	default: */
/* 		assert(!"TODO: handle syntax error"); */
/* 		break; */
/* 	} */

/* 	return node; */
/* } */

int main(void)
{
	Lexer lexer = lexer_new(EXPR_STR_LEN);
	
    puts("Mathex v0.0.1");
	puts("Ctrl + C to exit");

	Node *root = NULL;

	while (1) {
		lexer_reset(&lexer);
		fputs(">>> ", stdout);

		// TODO: Ctrl+D twice after typing something will result
		// in weird behavior when stopping (REPL Issue)
	    if ( fgets(lexer.content, lexer.capacity, stdin) == NULL) {
			break;
		}

		printf("%s", lexer.content);
		
		token_scan(&lexer);
		expr_parse2(&lexer);
		/* expr_eval(root); */
	}
	
	lexer_free(&lexer);
	printf("\n");
	return 0;
}
