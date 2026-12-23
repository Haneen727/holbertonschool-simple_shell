#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PROMPT "($) "
#define DELIMS " \t\r\n"

char **split_line(char *line);
int check_command(char *name, char *cmd, unsigned int line_no);
int run_command(char **args, char **env);

#endif /* SHELL_H */
