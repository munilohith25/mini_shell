#include "header.h"
#include "shell.h"

int main()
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
	return 0;
}
