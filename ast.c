#include <stdio.h>
#include <stdlib.h>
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
