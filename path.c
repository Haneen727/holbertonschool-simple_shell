#include "shell.h"

/**
 * get_path - finds the value of the PATH variable
 * @env: environment of the shell
 *
 * Return: value of PATH, or NULL if it is not set
 */
char *get_path(char **env)
{
	size_t i;

	for (i = 0; env[i] != NULL; i++)
	{
		if (strncmp(env[i], "PATH=", 5) == 0)
			return (env[i] + 5);
	}
	return (NULL);
}

/**
 * search_path - looks for an executable in every directory of PATH
 * @cmd: name of the command
 * @path: directories separated by colons
 *
 * Return: full path to free after use, or NULL if not found
 */
char *search_path(char *cmd, char *path)
{
	struct stat st;
	char *full;
	size_t len;

	full = malloc(strlen(path) + strlen(cmd) + 3);
	if (full == NULL)
		return (NULL);
	while (1)
	{
		len = strcspn(path, ":");
		if (len == 0)
			sprintf(full, "./%s", cmd);
		else
			sprintf(full, "%.*s/%s", (int)len, path, cmd);
		if (stat(full, &st) == 0 && S_ISREG(st.st_mode) &&
			access(full, X_OK) == 0)
			return (full);
		if (path[len] == '\0')
			break;
		path += len + 1;
	}
	free(full);
	return (NULL);
}

/**
 * find_command - finds the file to execute for a command
 * @cmd: command typed by the user
 * @env: environment of the shell
 *
 * Return: path to free after use, or NULL if not found
 */
char *find_command(char *cmd, char **env)
{
	struct stat st;
	char *path;

	if (strchr(cmd, '/') != NULL)
	{
		if (stat(cmd, &st) == -1)
			return (NULL);
		return (strdup(cmd));
	}
	path = get_path(env);
	if (path == NULL)
		return (NULL);
	return (search_path(cmd, path));
}
