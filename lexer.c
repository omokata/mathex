#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"

Lexer lexer_new(size_t capacity)
{
	Lexer lexer = {0};
	lexer.capacity = capacity;
	lexer.read_ptr = 0;
	lexer.content = calloc(capacity, sizeof(char));
	lexer.curr_token = (Token){0};
	lexer.next_token = (Token){0};
	return lexer;
}

void lexer_reset(Lexer *lexer)
{
	memset(lexer->content, 0, lexer->capacity);
	lexer->read_ptr = 0;
	lexer->curr_token = (Token){0};
	lexer->next_token = (Token){0};
}

void lexer_free(Lexer *lexer)
{
	free(lexer->content);
	if (lexer->curr_token.value != NULL)
		token_free(&lexer->curr_token);
	if (lexer->next_token.value != NULL)
		token_free(&lexer->next_token);
}

Token token_scan(Lexer *lexer)
{
	lexer->curr_token = lexer->next_token;	
	lexer->next_token = token_next(lexer);
	
	return lexer->curr_token;
}

Token token_new(TokenType tok_type, char *value)
{
	Token tok = {0};
	tok.tok_type = tok_type;
	size_t size = strlen(value) * sizeof(char) + 1;
	tok.value = malloc(size);
	strcpy(tok.value, value);
	return tok;
}

void token_free(Token *tok)
{
	free(tok->value);
}

Token token_next(Lexer *lexer)
{
	static char last_char = ' ';

	Token tok = {0};

	last_char = lexer->content[lexer->read_ptr];
	while (isspace(last_char)) {
		if (last_char == '\n') {
			last_char = ' ';
		    lexer->read_ptr = 0;
			tok = token_new(END, "END");
			return tok;
		}
	    lexer->read_ptr++;
		last_char = lexer->content[lexer->read_ptr];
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
		break;
	default:
		if (isdigit(last_char)) {
			char value[64];

			int i = 0;
			while (isdigit(last_char)) {
				value[i++] = last_char;
				last_char = lexer->content[++lexer->read_ptr];
			}

			value[i] = '\0';

			tok = token_new(INT, value);
			return tok;
		} else {
			tok = token_new(UNDEFINED, "UNDEFINED");
		}
	}

    lexer->read_ptr++;
	return tok;
}

bool is_token_op(TokenType tok_type)
{
	if (tok_type == PLUS || tok_type == MINUS || tok_type == MUL || tok_type == DIV) return true;
	return false;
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

void dump_token(Token token)
{
	printf("(%s, %s)\n", tok_type_to_str(token.tok_type), token.value);
}
