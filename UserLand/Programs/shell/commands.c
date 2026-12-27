/*
	Program: dOS-CLI; Module: Userland; Program: shell; File: commands.c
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
 * Builtin commands.
 */

#include <stdint.h>
#include <stdlib.h>

#include "shell.h"

extern void cmd_lspci(const struct shell_args_t* args);  // lspci.c

static void cmd_help(const struct shell_args_t* args) {
	(void)args;

	out("Available commands:\n");
	for (size_t i = 0; i < command_count; i++) {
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

const struct command_t commands[] = {
	{ "help",    cmd_help,    "show this help" },
	{ "echo",    cmd_echo,    "print arguments" },
	{ "meminfo", cmd_meminfo, "show free frames" },
	{ "uptime",  cmd_uptime,  "show time since boot" },
	{ "sleepms", cmd_sleepms, "wait for a number of milliseconds" },
	{ "clear",   cmd_clear,   "clear the screen" },
	{ "lspci",   cmd_lspci,   "list PCI devices" },
};

const size_t command_count = sizeof(commands) / sizeof(commands[0]);
