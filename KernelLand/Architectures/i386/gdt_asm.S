/*
 * We use a flat model, but for future-proofing `offset` is supported.
 * Call `gdt_set` with `offset=0`.
*/

.data
.align 4
gdtr:
	.word 0  # 16-bit GDT limit
	.long 0  # 32-bit GDT base address

.text
.globl gdt_set
.globl gdt_reload_segments

# void gdt_set(uint16_t limit, uint32_t base, uint32_t offset)
gdt_set:
	movw 4(%esp), %ax
	movw %ax, gdtr
	movl 8(%esp), %eax
	addl 12(%esp), %eax
	movl %eax, gdtr+2
	lgdt gdtr
	ret

# void gdt_reload_segments(void)
gdt_reload_segments:
	ljmp $0x08, $gdt_reload_segments.reload_CS
gdt_reload_segments.reload_CS:
	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	ret
