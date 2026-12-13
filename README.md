<div align="center">

# mysh

**A Unix shell hand-written in C. Pipes, redirections, `&&` / `||`, nothing but libc.**

![C](https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white)
![Build](https://img.shields.io/badge/build-make-427819?logo=gnu&logoColor=white)
![Runtime deps](https://img.shields.io/badge/runtime%20deps-libc%20only-brightgreen)

<img src="docs/demo.png" alt="mysh running pipes, redirections, && / || and builtins" width="900">

<sub>A real session, captured from <code>./mysh</code> in a pseudo-terminal.</sub>

</div>

## Highlights

- **Pipelines of any length**: `a | b | c | ...`, one process per stage.
- **Redirections** `>`, `>>` and `<`, anywhere in a command.
- **Command lists** with `;`, plus `&&` / `||` that react to the exit status.
- **Builtins**: `cd` (with `cd -` and bare `cd`), `setenv`, `unsetenv`, `exit <code>`.
- **PATH lookup** for external programs, with a clear `Command not found.` error.
- **Script friendly**: no prompt when stdin is not a terminal, and the exit status of the last command becomes the shell's own.
- **No runtime dependencies**: no readline, no parser generator, just libc and a small custom C library in `lib/my`. Building needs the CSFML headers, because `lib/my` also carries the graphics helpers it was shared with.

## Quickstart

```sh
make
./mysh
printf 'echo hi | tr a-z A-Z\nexit 3\n' | ./mysh ; echo $?   # HI, then 3
```

## How it works

```mermaid
flowchart LR
    A[input line] --> B[split_input<br/>tokens and operators]
    B --> C[command list<br/>argv + redirections + operator]
    C --> D{validate}
    D -- error --> E[report, run nothing]
    D -- ok --> F[executor<br/>builtin or PATH binary]
    F --> G[pipes, dup2, fork, wait]
```

Parsing and validation are separate passes: a missing redirection target or an ambiguous redirect is reported before anything is forked.

## Project layout

```
src/main.c           prompt, read, parse, execute loop
src/parse_input/     tokenizer, validation, command list builder
src/handle_streams/  pipes, operators, redirections
src/exec/            PATH lookup, fork/exec, builtins
lib/my/              custom C library (strings, memory, numbers)
```

`make re` rebuilds from scratch, `make fclean` removes the binary and the library.

**Not supported yet:** quoting, `$VAR` expansion, globbing and job control.
