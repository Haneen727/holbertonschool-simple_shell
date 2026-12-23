#include "shell.h"

/**
 * check_command - checks that a command can be executed, before any fork
 * @name: name of the shell (argv[0])
 * @cmd: command typed by the user
 * @path: file found for this command, NULL if there is none
 * @line_no: number of the current input line
 *
 * Return: 0 if it can run, 127 if not found, 126 if not executable
 */
int check_command(char *name, char *cmd, char *path, unsigned int line_no)
{
	struct stat st;

	if (path == NULL || stat(path, &st) == -1)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, line_no, cmd);
		return (127);
	}
	if (S_ISDIR(st.st_mode) || access(path, X_OK) == -1)
	{
		fprintf(stderr, "%s: %u: %s: Permission denied\n",
			name, line_no, cmd);
		return (126);
	}
	return (0);
}

/**
 * run_command - runs a command in a child process and waits for it
 * @path: file to execute
 * @args: command and its arguments, NULL-terminated
 * @env: environment of the command
 *
 * Return: exit status of the command
 */
int run_command(char *path, char **args, char **env)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, env);
		perror(path);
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

/**
 * execute_args - runs a built-in or finds and runs a program
 * @name: name of the shell (argv[0])
 * @args: command and its arguments, NULL-terminated
 * @env: environment of the shell
 * @line_no: number of the current input line
 *
 * Return: exit status of the command
 */
int execute_args(char *name, char **args, char **env, unsigned int line_no)
{
	char *path;
	int status;

	if (strcmp(args[0], "env") == 0 && args[1] == NULL)
		return (print_env(env));
	path = find_command(args[0], env);
	status = check_command(name, args[0], path, line_no);
	if (status == 0)
		status = run_command(path, args, env);
	free(path);
	return (status);
}
