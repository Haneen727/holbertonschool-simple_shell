#include "shell.h"

/**
 * main - entry point of a simple UNIX command interpreter
 * @ac: number of arguments (unused)
 * @av: arguments, av[0] is the name printed in error messages
 * @env: environment passed to the executed programs
 *
 * Return: exit status of the last command
 */
int main(int ac, char **av, char **env)
{
	char *line = NULL, **args;
	size_t size = 0;
	unsigned int line_no = 0;
	int status = 0, interactive = isatty(STDIN_FILENO);

	(void)ac;
	while (1)
	{
		if (interactive)
		{
			printf(PROMPT);
			fflush(stdout);
		}
		if (getline(&line, &size, stdin) == -1)
			break;
		line_no++;
		args = split_line(line);
		if (args == NULL)
			break;
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			free(line);
			return (status);
		}
		if (args[0] != NULL)
			status = execute_args(av[0], args, env, line_no);
		free(args);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
