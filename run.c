#include "run.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

int run(int argc, char** argv, int* status){
	(*status) = EXIT_SUCCESS;
	if(argc == 0){ return 1; }

	if(strncmp(argv[0], "exit", 4) == 0){
		printf("aww, bye bye\n");
		return 0;
	}
	else if(strncmp(argv[0], "echo", 4) == 0){
		for(int i = 1; i < argc; i++){
			printf("%s", argv[i]);
			if(i+1 < argc){
				printf(" ");
			}
		}
		printf("\n");
	}
	else if(strncmp(argv[0], "cd", 2) == 0){
		int res = chdir(argv[1]);
		if(res != 0){
			perror("cd");
		}
	}
	else {
		int pid = fork();
		if(pid == 0){
			// in child process
			if(execvp(argv[0], argv) == -1){
				fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
				(*status) = EXIT_FAILURE;
			}
			return 0;
		}
		else if(pid > 0){
			(*status) = waitpid(pid, NULL, 0);
		}
		else{
			perror("fork");
		}
	}
	
	return 1;
}
