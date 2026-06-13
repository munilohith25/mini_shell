#include"header.h"

int cntrl_C= 0;  // global flag to signal exit

void handler(int sig)
{
	if(sig == SIGINT)
	{
		cntrl_C= 1;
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

// Command: pwd (print working directory)
void cmd_pwd(char **args)
{
	char cwd[1024];
	if(getcwd(cwd, sizeof(cwd)) != NULL)
	{
		printf("%s\n", cwd);
	}
	else
	{
		perror("getcwd failed");
	}
}

// Command: cd (change directory)
void cmd_cd(char **args)
{
	if(args[1] == NULL)
	{
		fprintf(stderr, "cd: missing argument\n");
		return;
	}
	if(chdir(args[1]) != 0)
	{
		perror("cd failed");
	}
}

// Command: echo
void cmd_echo(char **args)
{
	for(int i = 1; args[i] != NULL; i++)
	{
		printf("%s ", args[i]);
	}
	printf("\n");
}

// Command: mkdir
void cmd_mkdir(char **args)
{
	if(args[1] == NULL)
	{
		fprintf(stderr, "mkdir: missing argument\n");
		return;
	}
	if(mkdir(args[1], 0777) != 0)
	{
		perror("mkdir failed");
	}
	else
	{
		printf("Directory '%s' created\n", args[1]);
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

void main()
{
	// Register signal handler for Ctrl+C using sigaction
	struct sigaction sa;
	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;  // Don't restart interrupted system calls
	sigaction(SIGINT, &sa, NULL);
	
	char line[200];
	while(1)
	{
		if(cntrl_C)
		{
			printf("Exiting from my_shell...\n");
			break;
		}
		
		printf("lohith-> ");
		fflush(stdout);
		if(fgets(line, sizeof(line), stdin) == NULL)
		{
			// Check if interrupted by signal
			if(errno == EINTR)
			{
				continue;
			}
			break;
		}
		line[strcspn(line, "\n")] = '\0';
		
		if(strcmp(line, "exit") == 0)
		{
			printf("Exiting from my_shell...\n");
			break; 
		}
		
		process_command(line);
	}
}
