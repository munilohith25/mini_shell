#include "header.h"
#include "shell.h"
#include "commands.h"

int cntrl_C = 0;  // global flag to signal exit

// Signal handler for Ctrl+C
void handler(int sig)
{
	if(sig == SIGINT)
	{
		cntrl_C = 1;
		printf("\n");
		fflush(stdout);
	}
}

// Parse command into arguments
void parse_command(char *input, char **args)
{
	int i = 0;
	args[i] = strtok(input, " ");
	while(args[i] != NULL)
	{
		i++;
		args[i] = strtok(NULL, " ");
	}
}

// Execute external commands using fork and execvp
void execute_external(char **args)
{
	pid_t pid = fork();
	if(pid == 0)
	{
		execvp(args[0], args);
		perror("exec failed");
		exit(1);
	}
	else if(pid > 0)
	{
		wait(NULL);
	}
	else
	{
		perror("fork failed");
	}
}

// Main command handler
void process_command(char *input)
{
	char *args[50];
	char input_copy[200];
	
	strcpy(input_copy, input);
	parse_command(input_copy, args);
	
	if(args[0] == NULL)
		return;

	// Built-in commands
	if(strcmp(args[0], "pwd") == 0)
	{
		cmd_pwd(args);
	}
	else if(strcmp(args[0], "cd") == 0)
	{
		cmd_cd(args);
	}
	else if(strcmp(args[0], "echo") == 0)
	{
		cmd_echo(args);
	}
	else if(strcmp(args[0], "mkdir") == 0)
	{
		cmd_mkdir(args);
	}
	// External commands (ls, cat, etc.)
	else if(strcmp(args[0], "ls") == 0 || strcmp(args[0], "cat") == 0 || 
	        strcmp(args[0], "rm") == 0 || strcmp(args[0], "touch") == 0)
	{
		execute_external(args);
	}
	else
	{
		printf("Unknown command: %s\n", args[0]);
	}
}
