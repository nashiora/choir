module choir;

import libc;

enum TokenKind {
	INVALID,
}

struct Token {
	TokenKind kind;
	Token* next;
}

struct Lexer {
	Context* context;
}

fn void
Lexer.init (&self, Context* context)
{
	*self = {
		.context = context,
	};
}

fn Token*
read_token (Lexer* lexer, String* rest, String cur)
	@local
{
	return null;
}

fn Token*
Lexer.read_tokens (&self, String text)
{
	if (text.starts_with("#!")) {
		sz? eol = text.index_of_char('\n');
		if (catch eol) return null;
		text = text[eol + 1..];
	}

	return null;
}
