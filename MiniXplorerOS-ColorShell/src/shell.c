
#include "terminal.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ __volatile__ ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

/* Poll keyboard for scancode (no interrupts) */
static uint8_t get_scancode(void) {
    /* Wait until output buffer full */
    while (!(inb(0x64) & 1)) {}
    return inb(0x60);
}

/* Simple US scancode set 1 -> ASCII map for common keys */
static char scancode_to_ascii(uint8_t sc) {
    static const char map[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,
    'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\','z','x',
    'c','v','b','n','m',',','.','/',0,'*',0,' ',0
    };
    if (sc < 128) return map[sc];
    return 0;
}

#define MAX_LINE 128

static void prompt(void) {
    terminal_write("mini> ");
}

void shell_run(void) {
    char line[MAX_LINE];
    size_t len = 0;
    uint8_t color_mode = 0;
    prompt();
    for (;;) {
        uint8_t sc = get_scancode();
        /* Ignore break codes (scancode > 0x80) */
        if (sc & 0x80) continue;
        char c = scancode_to_ascii(sc);
        if (!c) continue;
        if (c == '\\n') {
            terminal_putc('\\n');
            line[len] = '\\0';
            if (len > 0) {
                if (strcmp(line, "help") == 0) {
                    terminal_writeln("Available commands: help clear exit echo color");
                } else if (strcmp(line, "clear") == 0) {
                    terminal_clear();
                } else if (strncmp(line, "echo ", 5) == 0) {
                    terminal_write(line + 5);
                    terminal_putc('\\n');
                } else if (strcmp(line, "color") == 0) {
                    color_mode = (color_mode + 1) & 3;
                    if (color_mode == 0) {
                        terminal_set_color(15, 0); // white on black
                        terminal_writeln("Color: white on black");
                    } else if (color_mode == 1) {
                        terminal_set_color(14, 1); // yellow on blue
                        terminal_writeln("Color: yellow on blue");
                    } else if (color_mode == 2) {
                        terminal_set_color(10, 4); // light green on red
                        terminal_writeln("Color: green on red");
                    } else {
                        terminal_set_color(11, 0); // light cyan on black
                        terminal_writeln("Color: cyan on black");
                    }
                } else if (strcmp(line, "exit") == 0) {
                    terminal_writeln("Goodbye.");
                    for (;;) { __asm__ __volatile__("hlt"); }
                } else {
                    terminal_write("Unknown: ");
                    terminal_writeln(line);
                }
            }
            len = 0;
            prompt();
        } else if (c == '\\b') {
            if (len > 0) {
                len--;
                terminal_putc('\\b');
                terminal_putc(' ');
                terminal_putc('\\b');
            }
        } else {
            if (len < MAX_LINE-1) {
                line[len++] = c;
                terminal_putc(c);
            }
        }
    }
}
