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
char *get_path(char **env);
char *search_path(char *cmd, char *path);
char *find_command(char *cmd, char **env);
int print_env(char **env);
int check_command(char *name, char *cmd, char *path, unsigned int line_no);
int run_command(char *path, char **args, char **env);
int execute_args(char *name, char **args, char **env, unsigned int line_no);

#endif /* SHELL_H */
