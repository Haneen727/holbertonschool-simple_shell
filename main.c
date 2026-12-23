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
	char *line = NULL, *cmd;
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
		cmd = strtok(line, DELIMS);
		if (cmd == NULL)
			continue;
		status = check_command(av[0], cmd, line_no);
		if (status == 0)
			status = run_command(cmd, env);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
