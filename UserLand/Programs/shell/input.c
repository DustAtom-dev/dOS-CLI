/*
	Program: dOS-CLI; Module: Userland; Program: shell; File: input.c
	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>

	dOS-CLI is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	dOS-CLI is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*
 * Readline.
 */

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>

#include "shell.h"

/*
 * TODO: Ctrl-C / Ctrl-D.
 */
size_t read_line(char* buf) {
	size_t len = 0;

	for (;;) {
		char c = 0;
		if (sys_read(0, &c, 1) < 0) {
			continue;  // shouldn't happen
		}

		if (c == '\r' || c == '\n') {
			// Enter to send
			const char nl = '\n';
			sys_write(1, &nl, 1);
			break;
		}

		if (c == 0x7F || c == 0x08) {
			// Backspace
			if (len > 0) {
				len--;
				const char bs = '\b';
				sys_write(1, &bs, 1);
			}
			continue;
		}

		if (c < 0x20) {
			// Unknown control character, ignore
			continue;
		}

		if (len < SHELL_LINE_MAX - 1) {
			buf[len++] = c;
			sys_write(1, &c, 1);
		}
	}

	buf[len] = '\0';
	return len;
}

/*
 * Split a line in place on spaces.
 * Returns the token count, or -1 if there are too many tokens.
 * Prints the error upon failure.
 */
int tokenize(char* line, char** tokens) {
	size_t count = 0;
	char* p = line;

	while (*p != '\0') {
		while (*p == ' ' || *p == '\t') {
			p++;
		}
		if (*p == '\0') {
			break;
		}

		if (count >= SHELL_MAX_TOKENS) {
			out("shell: too many arguments\n");
			return -1;
		}

		tokens[count++] = p;
		while (*p != '\0' && *p != ' ' && *p != '\t') {
			p++;
		}

		if (*p != '\0') {
			*p = '\0';
			p++;
		}
	}

	return (int)count;
}

/* Token classes. */

// '-'
static bool shape_is_flag(const char* tok) {
	return tok[0] == '-' && isupper(tok[1]) && tok[2] == '\0';
}

// '-[A-Z][a-z]*'
static bool shape_is_option(const char* tok) {
	if (tok[0] != '-' || !isupper(tok[1])) {
		return false;
	}
	if (tok[2] == '\0') {
		return false;
	}

	for (size_t i = 2; tok[i] != '\0'; i++) {
		if (!islower(tok[i])) {
			return false;
		}
	}

	return true;
}

/* Parsing. */

bool parse_args(char** tokens, size_t count, struct shell_args_t* result) {
	result->count = 0;

	for (size_t i = 1; i < count; i++) {
		char* tok = tokens[i];

		if (result->count >= SHELL_MAX_ARGS) {
			out("shell: too many arguments\n");
			return false;
		}

		if (tok[0] != '-') {
			result->args[result->count].kind = TOKEN_POSITIONAL;
			result->args[result->count].text = tok;
			result->args[result->count].value = NULL;
			result->count++;
			continue;
		}

		if (shape_is_flag(tok)) {
			result->args[result->count].kind = TOKEN_FLAG;
			result->args[result->count].text = tok;
			result->args[result->count].value = NULL;
			result->count++;
			continue;
		}

		if (shape_is_option(tok)) {
			// The value must be the next token
			if (i + 1 >= count || tokens[i + 1][0] == '-') {
				out("shell: option '");
				out(tok);
				out("' requires a value\n");
				return false;
			}
			result->args[result->count].kind = TOKEN_OPTION;
			result->args[result->count].text = tok;
			result->args[result->count].value = tokens[++i];
			result->count++;
			continue;
		}

		out("shell: invalid argument: '");
		out(tok);
		out("'\n");
		return false;
	}

	return true;
}
