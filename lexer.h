#ifndef LEXER_H_
#define LEXER_H_

#include <stdbool.h>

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

typedef struct Lexer {
	char *content;
	size_t capacity;
	int read_ptr;
	Token curr_token;
	Token next_token;
} Lexer;

Lexer lexer_new(size_t capacity);
void lexer_reset(Lexer *lexer);
void lexer_free(Lexer *lexer);

Token token_new(TokenType tok_type, char *value);
void token_free(Token *tok);
Token token_next(Lexer *lexer);
Token token_scan(Lexer *lexer);
bool is_token_op(TokenType tok_type);

char *tok_type_to_str(TokenType tok_type);
void dump_token(Token token);

#endif // LEXER_H_
