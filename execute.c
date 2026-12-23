#include "shell.h"

/**
 * check_command - checks that a command can be executed, before any fork
 * @name: name of the shell (argv[0])
 * @cmd: path of the command
 * @line_no: number of the current input line
 *
 * Return: 0 if it can run, 127 if not found, 126 if not executable
 */
int check_command(char *name, char *cmd, unsigned int line_no)
{
	struct stat st;

	if (strchr(cmd, '/') == NULL || stat(cmd, &st) == -1)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, line_no, cmd);
		return (127);
	}
	if (S_ISDIR(st.st_mode) || access(cmd, X_OK) == -1)
	{
		fprintf(stderr, "%s: %u: %s: Permission denied\n",
			name, line_no, cmd);
		return (126);
	}
	return (0);
}

/**
 * run_command - runs a command in a child process and waits for it
 * @cmd: path of the command
 * @env: environment of the command
 *
 * Return: exit status of the command
 */
int run_command(char *cmd, char **env)
{
	char *args[2];
	pid_t pid;
	int status = 0;

	args[0] = cmd;
	args[1] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd, args, env);
		perror(cmd);
		_exit(126);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror("waitpid");
		return (1);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}
