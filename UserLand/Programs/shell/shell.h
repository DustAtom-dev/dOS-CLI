/*
	Program: dOS-CLI; Module: Userland; Program: shell; File: shell.h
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

#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include <sys/syscall.h>

#define SHELL_LINE_MAX   256
#define SHELL_MAX_TOKENS 32
#define SHELL_MAX_ARGS   32  // entry = option + value associated

/* Tokenization. */

/*
 * `TOKEN_POSITIONAL`:
 *  A simple positional argument.
 *
 * `TOKEN_FLAG`:
 *  `-X`
 *  `X` is a single capitalized letter.
 *
 *  `TOKEN_OPTION`:
 *  `-Name <value>`
 *  `Name` is a sequence of letters, the first one is capitalized.
 *  `<value>` is anything.
 */
enum shell_token_kind_t {
	TOKEN_POSITIONAL,
	TOKEN_FLAG,
	TOKEN_OPTION,
};

struct shell_arg_t {
	enum shell_token_kind_t kind;
	const char* text;   // token
	const char* value;  // option value
};

struct shell_args_t {
	size_t count;
	struct shell_arg_t args[SHELL_MAX_ARGS];
};

struct command_t {
	const char* name;                        // name
	void (*fn)(const struct shell_args_t*);  // function pointer
	const char* desc;                        // description
};

extern const struct command_t commands[];
extern const size_t command_count;

static inline void out(const char* s) {
	sys_write(1, s, strlen(s));
}

size_t read_line(char* buf);  // input.c
int tokenize(char* line, char** tokens);  // input.c
bool parse_args(char** tokens, size_t count, struct shell_args_t* result);  // input.c

#endif
