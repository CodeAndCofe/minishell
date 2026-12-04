# minishell
 
A small Bash-like shell written in C as part of the 42 curriculum. It reads a command line, parses it (quotes, pipes, redirections, heredocs, variable expansion), and executes it the way Bash would for the core feature set, including exit statuses and error messages.
 
> Authors: `asalaoui`, `aferryat` (42 logins from the file headers)
 
---
 
## Table of contents
 
1. [What it does](#what-it-does)
2. [Build and run](#build-and-run)
3. [Usage examples](#usage-examples)
4. [How it is implemented](#how-it-is-implemented)
5. [Project structure](#project-structure)
6. [Behaviours and limitations](#behaviours-and-limitations)
 
---
 
## What it does
 
- Interactive prompt (`minishell> `) using GNU **readline**, with command **history**.
- Runs executables found through `PATH`, or via an absolute or relative path (`/bin/ls`, `./a.out`).
- **Pipes**: `cmd1 | cmd2 | cmd3`.
- **Redirections**: `<` (input), `>` (output, truncate), `>>` (output, append), `<<` (heredoc).
- **Quotes**: single quotes keep text literal, double quotes keep text literal except for `$` expansion.
- **Environment variables**: `$VAR` and `$?` (exit status of the last command).
- **Builtins**: `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`.
- **Signals** that behave like Bash: `Ctrl-C`, `Ctrl-D`, `Ctrl-\`.
- Bash-style **exit statuses**: `126` (is a directory / not executable), `127` (command not found), `258` (syntax error), `255` (`exit` with a non-numeric argument), `128 + n` for processes killed by a signal.
- Syntax error detection: unclosed quotes, misplaced `|`, invalid `<` / `>` sequences, ambiguous redirects.
 
Bonus features (`&&`, `||`, parentheses, wildcards) are **not** implemented. The Makefile builds the mandatory part only.
 
---
 
## Build and run
 
### Requirements
 
- A C compiler (`cc`) and `make`
- The GNU **readline** library and headers
  - Debian/Ubuntu: `sudo apt install libreadline-dev`
  - macOS (Homebrew): `brew install readline`
 
### Build
 
The Makefile compiles with `-Wall -Wextra -Werror` and links against readline through a `READLINE` variable. By default that variable points to the 42 school Homebrew path (`/mnt/homes/asalaoui/.brew/opt/readline`), so **on any other machine you need to override it**:
 
```bash
# Linux (readline installed system-wide in /usr)
make READLINE=/usr
 
# macOS with Homebrew
make READLINE=$(brew --prefix readline)
 
# On a 42 machine, the default works
make
```
 
Other targets:
 
```bash
make clean    # remove object files
make fclean   # remove object files and the minishell binary
make re       # fclean + all
```
 
### Run
 
```bash
./minishell
```
 
The shell must be started from a real terminal. At startup it checks that stdin, stdout and stderr are TTYs and exits with an error otherwise, so piping input into it (`echo ls | ./minishell`) is not supported.
 
Leave the shell with `exit` or `Ctrl-D`.
 
---
 
## Usage examples
 
```text
minishell> echo "Hello $USER"
Hello alice
minishell> ls -l | grep minishell | wc -l
1
minishell> cat < Makefile > copy.txt
minishell> echo one >> log.txt
minishell> cat << EOF
> first line
> $HOME is expanded here
> EOF
minishell> export NAME=world
minishell> echo 'no $expansion here' "but $NAME here"
no $expansion here but world here
minishell> doesnotexist
doesnotexist : command not found
minishell> echo $?
127
minishell> ls | | wc
bash: syntax error near unexpected token `|'
```
 
---
 
## How it is implemented
 
Each input line goes through the same pipeline, driven by the loop in `main.c` (`statement()`): **read → check syntax → split into commands → expand → build structures → execute → clean up**.
 
### 1. Reading input (`tokens/lexer.c`)
 
`lexer()` installs the prompt signal handlers, calls `readline("minishell> ")`, and adds the line to the history. Empty or whitespace-only lines are ignored. `Ctrl-D` (readline returns `NULL`) prints `exit` and frees everything before leaving.
 
### 2. Syntax checking (`tokens/syntax_handler.c`)
 
Before anything is executed the raw line is validated:
 
- `is_qoute_error`: unclosed `'` or `"`.
- `is_pipe_error`: a leading `|`, `||`, or a trailing `|`.
- `check` / `redir_check`: invalid redirection sequences (`<<<`, `> >`, a redirection with no target, and so on).
 
Any error prints a Bash-style message and sets the exit status to `258`.
 
### 3. Splitting on pipes (`nodes/node_splite.c`)
 
`ft_split_node()` cuts the line at every `|` that is not inside quotes. The result is a linked list of `t_pipe` nodes, one per command, each holding the raw command string. The number of heredocs is counted (`tokens/herdoc_counter.c`), and the shell aborts if there are 16 or more, as Bash does.
 
### 4. Expansion (`expand/`)
 
- `$VAR` is replaced by its value from the shell's environment list; unknown variables expand to an empty string.
- `$?` is replaced by the last exit status.
- Expansion is skipped inside single quotes.
- Variables in redirection targets are expanded too (`expand_files.c`). If the result is ambiguous, the redirect is flagged and reported as `ambiguous redirect`.
- Quotes are removed afterwards (`tokens/remove.c`) so the command receives clean arguments.
 
### 5. Building the command structures (`nodes/`, `tokens/store.c`)
 
Each pipe segment is turned into a `t_list_p` node holding:
 
| Field | Type | Meaning |
|-------|------|---------|
| `words` | `t_word` list | the command name and its arguments |
| `file` | `t_files` list | every redirection, with a type (`REDIR_IN`, `REDIR_OUT`, `REDIR_APPEND`, `HEREDOC`), a target name, and an ambiguous-redirect flag |
| `next` | `t_list_p *` | the next command in the pipeline |
 
Redirections are parsed out of the command string (`nodes/files.c`) so that `cat < in > out file` and `> out echo hi` both work, and what is left becomes the argument list (`nodes/words.c`).
 
### 6. Heredocs (`tools/herdoc.c`, `tools/herdoc_tool.c`)
 
For every `<<` the shell creates a temporary file (`@my_file@N`), opens it once for writing and once for reading, and **immediately unlinks it**, so no file is left on disk. It then reads lines with `readline("> ")` until the delimiter is typed. If the delimiter was quoted, the lines are written literally; otherwise `$VAR` is expanded in each line. The read-end file descriptor is stored in `heredoc_fd` and later duplicated onto `stdin` by the executor. `Ctrl-C` during a heredoc cancels the whole command.
 
### 7. Execution (`src/exec/`)
 
`execution()` is the entry point:
 
1. Saves the current `stdin`/`stdout` with `dup`.
2. Pre-processes all heredocs.
3. Calls `run_childrens()`.
4. Waits for the children, computes the exit status, and **restores** `stdin`/`stdout` with `dup2`.
 
`run_childrens()` decides how to run the line:
 
- **A single builtin with no pipe** runs in the parent process (`ft_bltin_no_frk`), so `cd`, `export`, `unset` and `exit` actually change the shell's state.
- **Everything else** is forked: `ft_first_child` → `mid_child` (repeated) → `ft_last_child`. Pipes are created between neighbours, and each child wires its pipe ends and its redirections with `dup2` (`redir.c`) before running a builtin or calling `execve`.
 
Command lookup (`cmd.c`, `cmd_tool.c`):
 
- A name containing `/` is used as a path directly.
- Otherwise each directory in `PATH` is tried in order.
- A directory gives `is a directory` (126), a missing command gives `<cmd> : command not found` (127), and a path that does not exist gives `No such file or directory` (127).
 
The shell waits for the last command with `waitpid`, then reaps the remaining children. A process that died from a signal is reported through `ft_stat_signals`.
 
### 8. Builtins (`src/builtins/`)
 
| Builtin | Notes |
|---------|-------|
| `echo` | supports repeated `-n` flags |
| `cd` | relative/absolute paths, `cd` with no argument, updates `PWD` and `OLDPWD` |
| `pwd` | prints the working directory |
| `export` | adds or updates variables, supports `+=` append, validates identifiers, and lists variables sorted when called with no arguments |
| `unset` | removes variables |
| `env` | prints the environment |
| `exit` | numeric argument (mod 256), `too many arguments`, `numeric argument required` (255) |
 
### 9. Environment (`ft_en.c`)
 
The environment is a linked list of `t_env` nodes (`key`, `value`), built from `envp` at startup. It is converted back to a `char **` (`updated_env_exe`) when `execve` needs it, so changes made by `export` and `unset` are inherited by child processes.
 
### 10. Exit status (`ft_stat`)
 
A single function, `ft_stat()`, stores and returns the last exit status. Every part of the shell (builtins, executor, syntax errors, signal handlers) goes through it, and `$?` reads from it.
 
### 11. Signals (`src/signals/`)
 
| Context | `Ctrl-C` (SIGINT) | `Ctrl-\` (SIGQUIT) | `Ctrl-D` |
|---------|-------------------|--------------------|----------|
| At the prompt | new line and fresh prompt, status 1 | ignored | exits the shell |
| While a command runs | default (kills the child, prints a newline) | default (prints `Quit: 3`) | not applicable |
| In a heredoc | cancels the heredoc and returns to the prompt | ignored | ends the heredoc |
 
A single global variable, `g_signal`, carries the signal number, as the subject requires. The terminal attributes are saved and restored after each command so a misbehaving child cannot leave the terminal in a bad state.
 
### 12. Memory management (`garbage/`, `src/exec/gc.c`)
 
There are two cleanup mechanisms:
 
- **Parsing side**: a `t_collector` keeps track of every string, pipe node, command list and word/file list allocated while parsing (`garbage_str`, `garbage_pipe`, `garbage_list_p`, `garbage_list_c`). On a fatal error or on exit, `free_all()` releases all of it.
- **Execution side**: a `t_gc` list with `gc_malloc`, `gc_add` and `gc_free_all` holds the allocations made while executing (argument arrays, PATH splits, resolved command paths). It is freed after every command, so the long-running loop does not leak.
 
---
 
## Project structure
 
```text
minishell/
├── Makefile
├── main.c               # entry point and main loop
├── ft_en.c              # environment initialisation, TTY check
├── parse.h              # parsing-side prototypes
├── tokens/              # lexer, syntax errors, quote handling, heredoc counter
├── nodes/               # pipe splitting, words, redirection files
├── expand/              # $VAR and $? expansion
├── tools/               # heredoc logic and parsing helpers
├── dup/                 # string copy / trim / join helpers
├── garbage/             # parsing-side memory collector
├── utils/               # libft-style helpers (ft_strjoin, ft_split, ...)
└── src/
    ├── minishell.h      # structs and execution-side prototypes
    ├── builtins/        # echo, cd, pwd, export, unset, env, exit
    ├── exec/            # pipes, fork/exec, redirections, PATH lookup, gc
    └── signals/         # SIGINT / SIGQUIT handlers
```
 
---
 
## Behaviours and limitations
 
- Error messages from the parser start with `bash:` and those from the executor and builtins start with `minishell:`.
- The shell refuses to start when stdin, stdout or stderr is not a terminal.
- The `Makefile` has a hard-coded readline path for 42 machines, which you must override with `READLINE=...` elsewhere (see [Build](#build)).
- No bonus part: no `&&`, `||`, `( )` grouping, or `*` wildcards.
- Built with the 42 Norm in mind (short functions, no `for` loops, `(1) && (...)` one-line assignments).
 
