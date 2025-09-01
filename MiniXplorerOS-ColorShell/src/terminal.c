
#include "terminal.h"
#include <stdint.h>
#include <stddef.h>

static volatile uint16_t* const VGA_MEMORY = (uint16_t*)0xB8000;
static const size_t VGA_WIDTH = 80;
static const size_t VGA_HEIGHT = 25;
static size_t term_row = 0;
static size_t term_col = 0;
static uint8_t term_color = 0x0F; // white on black default

static uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t) uc | (uint16_t) color << 8;
}

void terminal_clear(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            VGA_MEMORY[y * VGA_WIDTH + x] = vga_entry(' ', term_color);
        }
    }
    term_row = 0;
    term_col = 0;
}

void terminal_initialize(void) {
    terminal_clear();
}

void terminal_set_color(uint8_t fg, uint8_t bg) {
    term_color = (bg << 4) | (fg & 0x0F);
}

static void terminal_newline(void) {
    term_col = 0;
    if (++term_row >= VGA_HEIGHT) {
        for (size_t y = 1; y < VGA_HEIGHT; y++) {
            for (size_t x = 0; x < VGA_WIDTH; x++) {
                VGA_MEMORY[(y-1)*VGA_WIDTH + x] = VGA_MEMORY[y*VGA_WIDTH + x];
            }
        }
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            VGA_MEMORY[(VGA_HEIGHT-1)*VGA_WIDTH + x] = vga_entry(' ', term_color);
        }
        term_row = VGA_HEIGHT - 1;
    }
}

void terminal_putc(char c) {
    if (c == '\\n') {
        terminal_newline();
        return;
    }
    const size_t idx = term_row * VGA_WIDTH + term_col;
    VGA_MEMORY[idx] = vga_entry((unsigned char)c, term_color);
    if (++term_col >= VGA_WIDTH) {
        terminal_newline();
    }
}

void terminal_write(const char* s) {
    for (size_t i = 0; s[i]; i++) terminal_putc(s[i]);
}

void terminal_writeln(const char* s) {
    terminal_write(s);
    terminal_putc('\\n');
}
