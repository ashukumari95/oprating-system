
/* Multiboot header + entry */
.section .multiboot
.align 4
.set MAGIC, 0x1BADB002
.set FLAGS, 0x00000003
.set CHECKSUM, -(MAGIC + FLAGS)
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .text
.global _start
.type _start, @function
_start:
    cli
    mov $stack_top, %esp
    mov $stack_top, %ebp

    call kmain

.halt:
    cli
    hlt
    jmp .halt

.section .bss
.align 16
.lcomm stack, 16384
.global stack_top
stack_top:
    .long stack + 16384
