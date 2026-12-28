# minishell

A small Unix shell written in C, built as a 1337 (42 Network) project. It provides an interactive prompt, runs commands, and supports a subset of common shell features (pipes, redirections, heredocs, and a set of builtins).

## Features

- Interactive prompt (`minishell$ `) with command history (readline).
- Executes external commands by resolving them from `PATH` (or via an absolute/relative path).
- Pipelines with `|`.
- Redirections: input `<`, output `>`, append `>>`.
- Heredoc `<<` (reads until a delimiter line).
- Environment management (internal environment copied from the parent process).
- Signal handling in interactive mode:
  - `Ctrl+C` (`SIGINT`): clears the current line and redisplays the prompt.
  - `Ctrl+\` (`SIGQUIT`): ignored.

### Builtins

| Builtin | Behavior |
|---|---|
| `echo` | Prints arguments. Supports `-n` (and repeated `-n` flags). Handles `$?` as a special case. |
| `cd` | Changes directory. Supports relative/absolute paths, `~` (HOME), and `-` (previous directory). Updates `PWD` and `OLDPWD`. |
| `pwd` | Prints the current working directory. |
| `export` | Sets/exports environment variables; with no arguments, lists them. |
| `unset` | Removes environment variables. |
| `env` | Prints the environment. |
| `exit` | Exits the shell. Supports a numeric exit status and reports invalid/extra arguments. |

## Build

Requirements: a C compiler (`cc`), `make`, and the readline library.

```bash
make
```

This builds the `minishell` binary (and the bundled `libft`).

Other targets:

```bash
make clean   # remove object files
make fclean  # remove object files and the binary
make re      # rebuild from scratch
```

## Run

```bash
./minishell
```

The shell expects no arguments.

## Usage examples

```bash
minishell$ echo hello world
hello world

minishell$ ls -l | grep .c
...

minishell$ cat < infile.txt | wc -l > out.txt

minishell$ cat << EOF
> hello
> EOF
hello

minishell$ export NAME=42
minishell$ env | grep NAME
NAME=42

minishell$ cd ..
minishell$ pwd
...
```

## Project structure

`	ext
.
|-- minishell.c          # entry point and main loop
|-- signals.c            # signal handling
|-- includes/            # headers (minishell.h, parsing.h, execution.h)
|-- parsing/             # tokenizer, pipeline parser, env copy/utils, expansion helpers
|-- execution/           # command execution, pipelines, heredoc, env helpers
|   -- builtins/        # echo, cd, pwd, export, unset, env, exit
|-- libft/               # bundled libft
-- ft_printf/           # bundled ft_printf (used by some builtins)
`

## Limitations / notes

This is a learning project and is **not** a full Bash implementation. Notable limitations based on the current code:

- General variable expansion (`$VAR`, `$?`) is not wired into command parsing/execution (an expansion helper exists, but the main loop does not apply it). `echo $?` is handled as a special case in `echo`.
- Quote handling is limited (quotes are tokenized but not fully stripped/processed).
- No support for `&&`, `||`, `;`, wildcards/globbing, subshells, or job control.
- Behavior may differ from Bash in edge cases.

## Authors

- Salah Eddine Hrimech (`shrimech`)
- `slaissam`

A 1337 (42 Network) minishell project.