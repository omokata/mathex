#include <stdio.h>
#include <string.h>

#define EXPR_STR_LEN 2048

int main(void)
{
	char expr_str[EXPR_STR_LEN];
	
    puts("Mathex v0.0.1");
	puts("Ctrl + C to exit");
	
	while (1) {
		fputs(">>> ", stdout);
		
	    fgets(expr_str, EXPR_STR_LEN, stdin);
		
		printf("hey you %s\n", expr_str);
	}
	printf("\n");
	return 0;
}
