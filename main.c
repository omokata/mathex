#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define EXPR_STR_LEN 2048

void expr_parse(char *expr)
{
	int c = 0;
	int i = 0;
	while (c != '\n') {
		c = expr[i++];

		if (isalpha(c)) {
			printf("Cannot parse alphabet, only math expression\n");
			break;
		}
		
		printf("%c", c);
		// TODO: Build a tree from the expression
	}
}

int main(void)
{
	char expr_str[EXPR_STR_LEN];
	
    puts("Mathex v0.0.1");
	puts("Ctrl + C to exit");
	
	while (1) {
		fputs(">>> ", stdout);
		
	    fgets(expr_str, EXPR_STR_LEN, stdin);
		
		expr_parse(expr_str);
	}
	printf("\n");
	return 0;
}
