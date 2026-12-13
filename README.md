# mysh

**A Unix shell written from scratch in C: pipes, redirections, `&&` / `||`, and zero dependencies.**

No readline, no parser generator. Every piece, from splitting the input line to forking and wiring file descriptors, is hand-written in C on top of a small custom library.

```sh
$> ls /var/log | grep -c log > /tmp/count.txt ; cat /tmp/count.txt
$> make 2>&1 || echo "build failed"
$> cd /tmp && pwd
$> cd -
```

## Features

- **Pipelines of any length**: `cmd1 | cmd2 | cmd3 | ...`, every stage runs in its own process connected by pipes.
- **Redirections**: `>` (truncate), `>>` (append), `<` (input), placed anywhere in a command.
- **Command lists**: `;` to chain commands, `&&` and `||` to run the next one only on success or failure.
- **PATH resolution** for external programs, plus clear `Command not found.` errors.
- **Builtins**: `cd` (with `cd -` and `cd` to home), `setenv`, `unsetenv`, `exit` with a status code.
- **Exit status propagation**: the shell returns the status of the last command, so it works in scripts and CI.
- **Interactive and piped modes**: shows a prompt in a terminal, stays silent when fed a script on stdin.
- **Memory safe by design**: every node, buffer and child path is freed, including error paths (checked with Valgrind).

## How it works

```
input line
   |
   v
split_input      tokenizes the line, isolating operators (| ; && || > >> <)
   |
   v
linked list      one node per command, holding its argv, its redirections
of commands      and the operator that links it to the next node
   |
   v
executor         resolves builtins or PATH binaries, sets up pipes and
                 redirections, forks, and waits on the last process of
                 each pipeline
```

Parsing and validation are separate steps: the parser only builds the command list, and a second pass reports errors such as a missing redirection target or an ambiguous redirect before anything runs.

## Build and run

Requires `gcc` and `make` on Linux or macOS.

```sh
make
./mysh
```

Run a script by piping it in:

```sh
printf 'echo hello | tr a-z A-Z\nexit 3\n' | ./mysh ; echo $?
```

`make re` rebuilds from scratch, `make fclean` removes the binary and the library.

## Project layout

```
src/
  main.c                    read, parse, execute loop
  parse_input/              tokenizer, input validation, command list builder
  handle_streams/           pipes, operators and redirections
  exec/                     PATH lookup, fork/exec, builtins
lib/my/                     custom C library (strings, memory, numbers)
```

## Limitations

- No quoting or variable expansion yet (`"..."`, `$VAR`).
- No job control (`&`, `fg`, `bg`) and no globbing.
