
#ifndef TERMINAL_H
#define TERMINAL_H

#include <stddef.h>
#include <stdint.h>

void terminal_initialize(void);
void terminal_putc(char c);
void terminal_write(const char* s);
void terminal_writeln(const char* s);
void terminal_clear(void);
void terminal_set_color(uint8_t fg, uint8_t bg);

#endif
