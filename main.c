#include <stdio.h>
#include "lexer.h"

#define EXPR_STR_LEN 2048



void expr_parse(char *expr)
{
	// TODO: Learn how to convert a bunch of token to AST
	Token tok = {0};
	while ((tok = token_next(expr)).tok_type != END) {
		dump_token(tok);
	    token_free(tok);
	}
	token_free(tok);
}

int main(void)
{
	char expr_str[EXPR_STR_LEN];
	
    puts("Mathex v0.0.1");
	puts("Ctrl + C to exit");
	
	while (1) {
		fputs(">>> ", stdout);

		// TODO: Ctrl+D twice after typing something will result
		// in weird behavior when stopping (REPL Issue)
	    if (fgets(expr_str, EXPR_STR_LEN, stdin) == NULL) {
			break;
		}
		
		expr_parse(expr_str);
	}
	printf("\n");
	return 0;
}
