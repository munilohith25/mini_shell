#include "header.h"
#include "commands.h"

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
