#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "ast.h"

Node *node_new(Token value)
{
	Node *node = malloc(sizeof(Node));
	if (node == NULL) return NULL;
	node->value = value;
	node->left = NULL;
	node->right = NULL;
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
		result = a / b;
	}

	return result;
}



int ast_eval_helper(Node *node)
{
	if (node == NULL) return 0;

	if (node->value.tok_type == INT)
		return atoi(node->value.value);

	char *op = node->value.value;

	int left = ast_eval_helper(node->left);
	int right = ast_eval_helper(node->right);

	return math_eval(left, op, right);
}

int ast_eval(Node *node)
{
	if (node == NULL) return 0;

	char *op = node->value.value;

	int left_expr_eval = ast_eval_helper(node->left);
	int right_expr_eval = ast_eval_helper(node->right);
	
	return math_eval(left_expr_eval, op, right_expr_eval);
}

// Traverse in post order
void ast_free(Node *node)
{
	if (node == NULL) return;
	
	if (node->left != NULL) {
		ast_free(node->left);
	}

	if (node->right != NULL) {
		ast_free(node->right);
	}

	token_free(&node->value);
	free(node);
}

void ast_dump(Node *node)
{
	static int depth = 0;
	
	if (node == NULL) return;

	for (int i = 0; i < depth; ++i) {
		printf(" ");
	}
	printf("|> ");
	dump_token(node->value);
	
	if (node->left != NULL) {
		depth++;		
		ast_dump(node->left);
	}

	if (node->right != NULL) {
		ast_dump(node->right);
		depth--;
	}
}
