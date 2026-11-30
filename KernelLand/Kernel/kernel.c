#include <stdio.h>

#include <Kernel/tty.h>
#include <Kernel/gdt.h>

void kernel_main(void) {
	terminal_initialize();
	puts("Initializing GDT...\n");
	gdt_init();
	puts("Init sequence complete!");
}
