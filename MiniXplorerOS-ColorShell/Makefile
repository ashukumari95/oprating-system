
CROSS   ?= i686-elf-
CC      := $(CROSS)gcc
AS      := $(CROSS)as
LD      := $(CROSS)gcc

CFLAGS  := -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32 -fno-omit-frame-pointer
LDFLAGS := -ffreestanding -O2 -nostdlib -m32 -Wl,-Map,build/kernel.map

SRC_C := src/kernel.c src/terminal.c src/shell.c
SRC_S := src/boot.s

OBJ := $(patsubst src/%.c,build/%.o,$(SRC_C)) $(patsubst src/%.s,build/%.o,$(SRC_S))

all: build/kernel.elf

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.s
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/kernel.elf: $(OBJ) linker.ld
	$(LD) $(LDFLAGS) -T linker.ld $(OBJ) -o $@ -lgcc

iso: all
	@mkdir -p iso/boot/grub
	cp build/kernel.elf iso/boot/kernel.elf
	printf 'set timeout=0\nset default=0\nmenuentry "MiniXplorer OS - ColorShell" {\n  multiboot /boot/kernel.elf\n  boot\n}\n' > iso/boot/grub/grub.cfg
	grub-mkrescue -o build/minixplorer.iso iso

run: iso
	qemu-system-i386 -cdrom build/minixplorer.iso -m 256M -smp 1 -net none

clean:
	rm -rf build iso/boot/kernel.elf build/minixplorer.iso

.PHONY: all iso run clean
