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
		if (args[0] != NULL)
		{
			status = check_command(av[0], args[0], line_no);
			if (status == 0)
				status = run_command(args, env);
		}
		free(args);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
