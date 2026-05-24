# Custom Unix Shell in C

A small Unix-like shell implemented in C as part of an Operating Systems course project.

## Features

- Execute Linux commands using `execvp`
- Foreground and background process execution
- Background execution using `&`
- Command history support
- Re-run previous commands using:
  - `!!` → run last command
  - `!n` → run command number `n`
- Built-in `history` command
- Process management using `fork()` and `waitpid()`

## Concepts Practiced

- Linux system calls
- Process creation and synchronization
- Command parsing
- Linked lists
- Dynamic memory allocation
- Basic shell behavior

## Compilation

```bash
gcc -Werror -std=c99 myshell.c -o myshell
