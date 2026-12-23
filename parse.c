#include "shell.h"

/**
 * split_line - splits a line into a NULL-terminated array of words
 * @line: line to split, modified by strtok
 *
 * Return: array of words to free after use, or NULL if malloc fails
 */
char **split_line(char *line)
{
	char **args;
	size_t i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
	{
		perror("malloc");
		return (NULL);
	}
	args[i] = strtok(line, DELIMS);
	while (args[i] != NULL)
	{
		i++;
		args[i] = strtok(NULL, DELIMS);
	}
	return (args);
}
