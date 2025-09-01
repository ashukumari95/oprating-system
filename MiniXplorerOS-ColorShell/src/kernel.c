
#include "terminal.h"
#include <stdint.h>

extern void shell_run(void);

void kmain(void) {
    terminal_initialize();
    // colourful welcome: set yellow on blue, print banner, then reset
    terminal_set_color(14, 1); // yellow on blue
    terminal_writeln("========================================");
    terminal_writeln("   Welcome to MiniXplorerOS - ColorShell  ");
    terminal_writeln("========================================");
    terminal_set_color(11, 0); // cyan on black
    terminal_writeln("Type 'help' for commands. Try 'color' to change colors.");
    terminal_writeln("");
    shell_run();
    for (;;) { __asm__ __volatile__("hlt"); }
}
