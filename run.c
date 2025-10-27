#include "run.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int run(int argc, char** argv){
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
			fprintf(stderr, "cd: %s\n", strerror(errno));
		}
	}
	
	return 1;
}
