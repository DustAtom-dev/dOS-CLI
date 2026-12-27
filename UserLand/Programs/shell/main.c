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

#include "shell.h"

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
		for (size_t i = 0; i < command_count; i++) {
			if (strcmp(commands[i].name, word) == 0) {
				cmd = &commands[i];
				break;
			}
		}
		if (cmd == NULL) {
			const struct command_t* prefix = NULL;
			size_t matches = 0;
			for (size_t i = 0; i < command_count; i++) {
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
