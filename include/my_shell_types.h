#ifndef MY_SHELL_TYPES_H
#define MY_SHELL_TYPES_H

#include <stdbool.h>

typedef struct {
	char **args;
	char *input_file;
	char *output_file;
	bool append;
} Command;

typedef struct {
	Command *cmds;
	int count;
} Pipeline;

#endif
