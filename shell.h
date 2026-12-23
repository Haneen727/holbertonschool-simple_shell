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

int check_command(char *name, char *cmd, unsigned int line_no);
int run_command(char *cmd, char **env);

#endif /* SHELL_H */
