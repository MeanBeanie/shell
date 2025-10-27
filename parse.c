#include "parse.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* get_line(void){
	char* res = calloc(8, sizeof(char));
	int cap = 8;
	int size = 0;

	do {
		char c = fgetc(stdin);
		if(size >= cap){
			cap *= 2;
			res = realloc(res, cap);
		}
		res[size++] = c;
	} while(res[size-1] != '\n' && res[size-1] != '\0');

	// overwrite terminating newline with a null-terminator
	res[size-1] = '\0';

	return res;
}

#define CMD_DELIM "\t\n\r "
int parse_args(char* line, char*** argv){
	(*argv) = calloc(8, sizeof(char*));
	int cap = 8;
	int size = 0;

	char* tok = strtok(line, CMD_DELIM);

	while(tok != NULL){
		if(size >= cap){
			cap *= 2;
			(*argv) = realloc((*argv), cap*sizeof(char*));
		}
		(*argv)[size++] = tok;
		tok = strtok(NULL, CMD_DELIM);
	}

	return size;
}
