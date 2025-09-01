
MiniXplorerOS-ColorShell
========================

A tiny educational OS that boots via GRUB and provides a colorful text-mode shell.
Commands: help, clear, exit, echo, color

How to run (WSL / Linux recommended):
1. sudo apt update
2. sudo apt install build-essential nasm qemu-system-x86 xorriso grub-pc-bin make unzip -y
3. unzip MiniXplorerOS-ColorShell.zip
4. cd MiniXplorerOS-ColorShell
5. make
6. make iso
7. make run

Notes:
- Keyboard input uses polled PS/2 scancodes (simple). Letters, numbers, space, backspace, enter should work.
- 'color' command toggles text color scheme for demo.
