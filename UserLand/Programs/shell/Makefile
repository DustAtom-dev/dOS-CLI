#
#	Program: dOS-CLI; Module: Userland; Program: shell; File: Makefile
#	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>
#
#	dOS-CLI is free software: you can redistribute it and/or modify
#	it under the terms of the GNU General Public License as published by
#	the Free Software Foundation, either version 3 of the License, or
#	(at your option) any later version.
#
#	dOS-CLI is distributed in the hope that it will be useful,
#	but WITHOUT ANY WARRANTY; without even the implied warranty of
#	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#	GNU General Public License for more details.
#
#	You should have received a copy of the GNU General Public License
#	along with this program.  If not, see <https://www.gnu.org/licenses/>.
#

DEFAULT_HOST!=../../../default-host.sh
HOST?=DEFAULT_HOST
HOSTARCH!=../../../target-triplet-to-arch.sh $(HOST)

CFLAGS?=-O2 -g
CPPFLAGS?=
LDFLAGS?=
LIBS?=

DESTDIR?=
PREFIX?=/usr/local
EXEC_PREFIX?=$(PREFIX)
BINDIR?=$(EXEC_PREFIX)/bin

WARNINGS := -Wall -Wextra -pedantic -Wshadow -Wpointer-arith -Wcast-align \
            -Wwrite-strings -Wredundant-decls -Wnested-externs -Winline \
			-Wno-long-long -Wconversion -Wstrict-prototypes
CFLAGS:=$(CFLAGS) -ffreestanding -mgeneral-regs-only $(WARNINGS)
CPPFLAGS:=$(CPPFLAGS)
LDFLAGS:=$(LDFLAGS) -T linker.ld -nostdlib
LIBS:=$(LIBS) -lc -lgcc

PROGRAM=shell

OBJS=\
main.o \
input.o \
commands.o \
lspci.o \

.PHONY: all clean install
.SUFFIXES: .o .c

all: $(PROGRAM)

$(PROGRAM): $(OBJS) linker.ld
	$(CC) -o $@ $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBS)

.c.o:
	$(CC) -MD -c $< -o $@ -std=gnu11 $(CFLAGS) $(CPPFLAGS)

clean:
	rm -f $(PROGRAM)
	rm -f $(OBJS) *.o
	rm -f $(OBJS:.o=.d) *.d

install: $(PROGRAM)
	mkdir -p $(DESTDIR)$(BINDIR)
	cp $(PROGRAM) $(DESTDIR)$(BINDIR)

-include $(OBJS:.o=.d)
