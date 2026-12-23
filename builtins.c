#include "shell.h"

/**
 * print_env - built-in env, prints the current environment
 * @env: environment of the shell
 *
 * Return: always 0
 */
int print_env(char **env)
{
	size_t i;

	for (i = 0; env[i] != NULL; i++)
		printf("%s\n", env[i]);
	fflush(stdout);
	return (0);
}
