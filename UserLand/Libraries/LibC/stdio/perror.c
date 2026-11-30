#include <stdio.h>

void perror(const char* string) {
	// Once proper stdout/stderr is implemented, change for stderr
	puts(string);
}