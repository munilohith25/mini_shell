# Mini Shell - Project Documentation

A simple shell implementation with modular code structure.

## Project Structure

```
mini_shell/
├── main.c           # Main shell loop and entry point
├── shell.c          # Shell utilities (parsing, execution, signal handling)
├── shell.h          # Shell function declarations
├── commands.c       # Built-in command implementations
├── commands.h       # Built-in command declarations
├── header.h         # Common includes
├── Makefile         # Build configuration
└── .gitignore       # Git ignore rules
```

## Building

**Using Makefile (recommended):**
```bash
make              # Compile the project
make clean        # Remove object files and executable
make rebuild      # Clean and recompile
make run          # Compile and run the shell
```

**Manual compilation:**
```bash
gcc -Wall -Wextra -std=c99 -o a.out main.c shell.c commands.c
```

## Supported Commands

### Built-in Commands
- `pwd` - Print working directory
- `cd <dir>` - Change directory
- `echo <text>` - Print text to stdout
- `mkdir <dir>` - Create a directory
- `exit` - Exit the shell

### External Commands
Supports any system command: `ls`, `cat`, `rm`, `touch`, etc.

## Signal Handling

- **Ctrl+C (SIGINT)** - Gracefully exits the shell
- Uses `sigaction()` for reliable signal handling

## File Descriptions

| File | Purpose |
|------|---------|
| `main.c` | Entry point with main shell loop |
| `shell.c` | Core shell functions (parse, execute, process) |
| `shell.h` | Function declarations for shell utilities |
| `commands.c` | Implementation of built-in commands |
| `commands.h` | Function declarations for commands |
| `header.h` | Common includes and POSIX definitions |
| `Makefile` | Build automation |

## Usage

```bash
./a.out          # Start the shell
lohith-> pwd     # Run a command
lohith-> exit    # Exit the shell
```

## Version Control

Git is set up for version tracking:
```bash
git status       # Check status
git log          # View commit history
git add .        # Stage changes
git commit -m "message"  # Commit changes
```

## Adding New Commands

1. Add function declaration to `commands.h`
2. Implement the function in `commands.c`
3. Add a check in `process_command()` in `shell.c`
4. Recompile with `make`
5. Commit changes with `git commit`

Example:
```c
// In commands.h
void cmd_help(char **args);

// In commands.c
void cmd_help(char **args) {
    printf("Available commands: pwd, cd, echo, mkdir, exit\n");
}

// In shell.c (process_command function)
else if(strcmp(args[0], "help") == 0) {
    cmd_help(args);
}
```
