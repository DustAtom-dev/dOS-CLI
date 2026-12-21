/*
	Program: dOS-CLI; Module: Userland; Program: shell; File: main.c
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

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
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

static void out(const char* s) {
	sys_write(1, s, strlen(s));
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

static bool parse_args(char** tokens, size_t count, struct shell_args_t* result) {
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

/* Readline. */

/*
 * TODO: Ctrl-C / Ctrl-D.
 */
static size_t read_line(char* buf) {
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
static int tokenize(char* line, char** tokens) {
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

/* Builtin commands. */

struct command_t {
	const char* name;                        // Name
	void (*fn)(const struct shell_args_t*);  // Function pointer
	const char* desc;                        // Description
};

static void cmd_help(const struct shell_args_t* args);
static void cmd_echo(const struct shell_args_t* args);
static void cmd_meminfo(const struct shell_args_t* args);
static void cmd_uptime(const struct shell_args_t* args);
static void cmd_sleepms(const struct shell_args_t* args);
static void cmd_clear(const struct shell_args_t* args);

static const struct command_t commands[] = {
	{ "help",    cmd_help,    "show this help" },
	{ "echo",    cmd_echo,    "print arguments" },
	{ "meminfo", cmd_meminfo, "show free frames" },
	{ "uptime",  cmd_uptime,  "show time since boot" },
	{ "sleepms", cmd_sleepms, "wait for a number of milliseconds" },
	{ "clear",   cmd_clear,   "clear the screen" },
};

#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))

static void cmd_help(const struct shell_args_t* args) {
	(void)args;

	out("Available commands:\n");
	for (size_t i = 0; i < COMMAND_COUNT; i++) {
		out("  ");
		out(commands[i].name);
		out("  -  ");
		out(commands[i].desc);
		out("\n");
	}
}

static void cmd_echo(const struct shell_args_t* args) {
	for (size_t i = 0; i < args->count; i++) {
		if (i > 0) {
			out(" ");
		}

		out(args->args[i].text);

		if (args->args[i].kind == TOKEN_OPTION) {
			out(" ");
			out(args->args[i].value);
		}
	}
	out("\n");
}

static void cmd_meminfo(const struct shell_args_t* args) {
	(void)args;

	char num[16];
	itoa((long)sys_meminfo(), 10, false, true, num);

	out("free frames: ");
	out(num);
	out("\n");
}

static void cmd_uptime(const struct shell_args_t* args) {
	(void)args;

	uint64_t ns = 0;
	if (sys_time(&ns) < 0) {
		out("shell: the clock is not available\n");
		return;
	}

	// UGLY: replace once we have proper printf formatting

	char num[24];

	out("uptime: ");
	itoa((long)(ns / 1000000000ull), 10, false, true, num);
	out(num);
	out(" s ");
	itoa((long)((ns % 1000000000ull) / 1000000ull), 10, false, true, num);
	out(num);
	out(" ms\n");
}

static void cmd_sleepms(const struct shell_args_t* args) {
	int millis = 500;

	if (args->count > 0 && args->args[0].kind == TOKEN_POSITIONAL) {
		millis = atoi(args->args[0].text);
	}

	if (millis < 0) {
		out("shell: sleep: illegal duration\n");
		return;
	}

	sys_sleep((uint32_t)((uint64_t)millis));
}

static void cmd_clear(const struct shell_args_t* args) {
	(void)args;

	sys_clear();
}

/* Mainloop. */

void main(void) {
	char line[SHELL_LINE_MAX];
	char* tokens[SHELL_MAX_TOKENS];

	out("dOS-CLI shell\n");
	out("Type 'help' for available commands (there are few).\n");

	for (;;) {
		out("dOS> ");  // prompt

		if (read_line(line) == 0) {
			// empty line, reprompt
			continue;
		}

		const int ntokens = tokenize(line, tokens);
		if (ntokens <= 0) {
			// error or empty
			continue;
		}

		const char* word = tokens[0];
		if (word[0] == '-') {
			out("shell: invalid command: '");
			out(word);
			out("'\n");
			continue;
		}

		/*
		 * TODO: Put in a function.
		 * A command is valid if one these two conditions is valid:
		 * 1. The command is exact.
		 * 2. A command that begins with the same sequence of letter
		 * the user typed exists, and there is no conflicts.
		*/
		const struct command_t* cmd = NULL;
		for (size_t i = 0; i < COMMAND_COUNT; i++) {
			if (strcmp(commands[i].name, word) == 0) {
				cmd = &commands[i];
				break;
			}
		}
		if (cmd == NULL) {
			const struct command_t* prefix = NULL;
			size_t matches = 0;
			for (size_t i = 0; i < COMMAND_COUNT; i++) {
				if (strncmp(commands[i].name, word, strlen(word)) == 0) {
					prefix = &commands[i];
					matches++;
					if (matches > 1) {
						break;
					}
				}
			}

			if (matches == 0) {
				// 404
				out("shell: command not found: '");
				out(word);
				out("'\n");
				continue;
			}
			if (matches > 1) {
				// 409
				out("shell: conflict: '");
				out(word);
				out("' matches multiple commands\n");
				continue;
			}
			cmd = prefix;
		}

		struct shell_args_t args;
		if (!parse_args(tokens, (size_t)ntokens, &args)) {
			// Bogus input
			continue;
		}

		cmd->fn(&args);
	}
}

// Entrypoint
__attribute__((__noreturn__)) void _start(void) {
	main();

	// At this point, we're dead...
	sys_exit(1);
}
