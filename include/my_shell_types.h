#ifndef MY_SHELL_TYPES_H
#define MY_SHELL_TYPES_H

#include <stdbool.h>

struct command{
	char **args;
	char *input_file;
	char *output_file;
	bool append;
};

struct pipeline {
	struct command *cmds;
	int count;
};

#endif
