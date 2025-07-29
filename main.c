#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define EXPR_STR_LEN 2048

typedef enum {
	PLUS,
	MINUS,
	MUL,
	DIV,

	L_PAREN,
	R_PAREN,

	INT,
	END,
	UNDEFINED,
} TokenType;

typedef struct {
	TokenType tok_type;
	char *value;
} Token;

Token token_new(TokenType tok_type, char *value)
{
	Token tok = {0};
	tok.tok_type = tok_type;
	size_t size = strlen(value) * sizeof(char) + 1;
	tok.value = malloc(size);
	strcpy(tok.value, value);
	return tok;
}

void token_free(Token tok)
{
	free(tok.value);
}

Token token_next(char *content)
{
	static char last_char = ' ';
	static int ptr = 0;

	Token tok = {0};

	last_char = content[ptr];
	while (isspace(last_char)) {
		if (last_char == '\n') {
			last_char = ' ';
			ptr = 0;
			tok = token_new(END, "END");
			return tok;
		}
		ptr++;
		last_char = content[ptr];
	}

	switch (last_char) {
	case '+':
		tok = token_new(PLUS, "+");
		break;
	case '-':
		tok = token_new(MINUS, "-");
		break;
	case '*':
		tok = token_new(MUL, "*");
		break;
	case '/':
		tok = token_new(DIV, "/");
		break;
	case ')':
		tok = token_new(R_PAREN, ")");
		break;
	case '(':
		tok = token_new(L_PAREN, "(");
		break;
	case EOF:
		tok = token_new(END, "END");
	default:
		if (isdigit(last_char)) {
			char value[64];

			int i = 0;
			while (isdigit(last_char)) {
				value[i++] = last_char;
				last_char = content[++ptr];
			}

			value[i] = '\0';

			tok = token_new(INT, value);
			return tok;
		} else {
			tok = token_new(UNDEFINED, "UNDEFINED");
		}
	}

	ptr++;
	return tok;
}

char *tok_type_to_str(TokenType tok_type)
{
	switch (tok_type) {
	case PLUS:
		return "PLUS";
	case MINUS:
		return "MINUS";
	case MUL:
		return "MUL";
	case DIV:
		return "DIV";
	case L_PAREN:
		return "L_PAREN";
	case R_PAREN:
		return "R_PAREN";
	case INT:
		return "INT";
	case END:
		return "END";
	default:
		return "UNDEFINED";
	}
}

void dump_token(Token token) {
	printf("(%s, %s)\n", tok_type_to_str(token.tok_type), token.value);
}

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
