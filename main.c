#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "lexer.h"
#include "ast.h"

#define EXPR_STR_LEN 2048

TreeNode_t *parse_expr(Lexer *lexer, AST_t *ast);
TreeNode_t *parse_term(Lexer *lexer, AST_t *ast);
TreeNode_t *parse_factor(Lexer *lexer, AST_t *ast);

void expr_eval(TreeNode_t *node)
{
	ast_dump(node);

	/* int result = ast_eval(node); */
	/* printf("%d\n", result); */
	
	ast_free(node);
}

TreeNode_t *parse_expr(Lexer *lexer, AST_t *ast)
{
	TreeNode_t *term_node = parse_term(lexer, ast);
	assert(term_node != NULL);
	if (term_node == NULL) {
		return NULL;
	}

	while (1) {
		Token tok = lexer->next_token;
		if (tok.tok_type == PLUS) {
			tok = token_scan(lexer);			
			TreeNode_t *plus_node = tree_node_new(BinaryOp, tok);
			plus_node->node->binary_op.left = term_node;
			plus_node->node->binary_op.right = parse_term(lexer, ast);
			term_node = plus_node;
		} else if (tok.tok_type == MINUS) {
			tok = token_scan(lexer);			
			TreeNode_t *minus_node = tree_node_new(BinaryOp, tok);
			minus_node->node->binary_op.left = term_node;
			minus_node->node->binary_op.right = parse_term(lexer, ast);
			term_node = minus_node;
		} else {
			return term_node;
		}
	}
}

TreeNode_t *parse_term(Lexer *lexer, AST_t *ast)
{
	TreeNode_t *fact_node = parse_factor(lexer, ast);
	assert(fact_node != NULL);
	if (fact_node == NULL) {
		return NULL;
	}

	while (1) {
		Token tok = lexer->next_token;
		if (tok.tok_type == MUL) {
			tok = token_scan(lexer);
			TreeNode_t *mul_node = tree_node_new(BinaryOp, tok);
			mul_node->node->binary_op.left = fact_node;
			mul_node->node->binary_op.right = parse_factor(lexer, ast);
			fact_node = mul_node;
		} else if (tok.tok_type == DIV) {
			tok = token_scan(lexer);
			TreeNode_t *div_node = tree_node_new(BinaryOp, tok);
			div_node->node->binary_op.left = fact_node;
			div_node->node->binary_op.right = parse_factor(lexer, ast);
			fact_node = div_node;
		} else {
			return fact_node;
		}
	}

	return fact_node;
}

TreeNode_t *parse_factor(Lexer *lexer, AST_t *ast)
{
	Token tok = token_scan(lexer);
	if (tok.tok_type == INT) {
		return tree_node_new(Literal, tok);
	} else if (tok.tok_type == L_PAREN) {
		TreeNode_t *in_paren_node = parse_expr(lexer, ast);
		Token tok = token_scan(lexer);
		if (tok.tok_type != R_PAREN) {
			return NULL;
		}
		return in_paren_node;
	} else if (tok.tok_type == MINUS) {
		TreeNode_t *neg_node = tree_node_new(UnaryOp, tok);
		neg_node->node->unary_op.left = parse_factor(lexer, ast);
		return neg_node;
	} else {
		return NULL;
	}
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

	TreeNode_t *root = NULL;

	while (1) {
		lexer_reset(&lexer);
		fputs(">>> ", stdout);

		// TODO: Ctrl+D twice after typing something will result
		// in weird behavior when stopping (REPL Issue)
	    if ( fgets(lexer.content, lexer.capacity, stdin) == NULL) {
			break;
		}

		/* printf("%s", lexer.content); */
		
		token_scan(&lexer);
		/* expr_parse2(&lexer); */
	    root = parse_expr(&lexer, NULL);
		assert(root != NULL);
		expr_eval(root);
	}
	
	lexer_free(&lexer);
	printf("\n");
	return 0;
}
