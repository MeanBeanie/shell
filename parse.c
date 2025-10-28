#include "parse.h"
#include <stdio.h>
#include <stdlib.h>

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

	if(line[0] == '\n' || line[0] == '\0'){ return 0; }
	char* start = line;

	while(1){
		if(*line == ' '
		|| *line == '\n'
		|| *line == '\t'
		|| *line == '\r'
		|| *line == '\0'
		){
			if(size >= cap){
				cap *= 2;
				(*argv) = realloc((*argv), cap*sizeof(char*));
			}
			(*argv)[size++] = start;
			if(*line == '\0'){ break; }

			start = line+1;
			(*line) = '\0';
		}
		else if(*line == '"'){
			line++;
			start = line;
			while(*line != '"'){
				if(*line == '\0'){
					fprintf(stderr, "unclosed string\n");
					return 0;
				}
				line++;
			}
			(*argv)[size++] = start;
			(*line) = '\0';
			if(*(line+1) == '\0'){ break; }
		}

		line++;
	}

	return size;
}
