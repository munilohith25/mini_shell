#ifndef SHELL_H
#define SHELL_H

// Shell utility functions
void parse_command(char *input, char **args);
void execute_external(char **args);
void process_command(char *input);
void handler(int sig);

extern int cntrl_C;

#endif
