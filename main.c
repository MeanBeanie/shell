#include "parse.h"
#include "run.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void){ // TODO add command line args
	char* line = NULL;
	char** argv = NULL;

	char cwd[128] = {0};
	int status = EXIT_SUCCESS;

	int running = 1;
	while(running){
		getcwd(cwd, 128);
		printf("%s $ ", cwd);
		line = get_line();
		int argc = parse_args(line, &argv);

		if(!run(argc, argv, &status)){
			running = 0;
		}

		// freeing line frees each of the args since they're all substrings
		free(line);
		free(argv);
	}

	return status;
}
