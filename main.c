/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 17:18:06 by alnassar          #+#    #+#             */
/*   Updated: 2025/08/10 00:41:40 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	check_arguments(int argc)
{
	if (argc != 5)
	{
		write(2, "Usage: ./pipex infile cmd1 cmd2 outfile\n", 40);
		exit(1);
	}
}

void	create_processes(char **argv, char **envp, int *pipefd)
{
	pid_t	pid1;
	pid_t	pid2;
	int		status1;
	int		status2;

	pid1 = fork();
	if (pid1 == -1)
		error_exit("Fork failed");
	if (pid1 == 0)
		child_one(argv, envp, pipefd);
	pid2 = fork();
	if (pid2 == -1)
		error_exit("Fork failed");
	if (pid2 == 0)
		child_two(argv, envp, pipefd);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid1, &status1, 0);
	waitpid(pid2, &status2, 0);
	if (WIFEXITED(status2))
		exit(WEXITSTATUS(status2));
	else
		exit(1);
}

int	main(int argc, char **argv, char **envp)
{
	int	pipefd[2];

	check_arguments(argc);
	if (pipe(pipefd) == -1)
		error_exit("Pipe creation failed");
	create_processes(argv, envp, pipefd);
	return (0);
}
