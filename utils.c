/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 23:12:28 by alnassar          #+#    #+#             */
/*   Updated: 2025/08/10 00:41:14 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	child_one(char **argv, char **envp, int *pipefd)
{
	setup_child_one_fds(argv, pipefd);
	execute_cmd(argv[2], envp);
}

void	child_two(char **argv, char **envp, int *pipefd)
{
	setup_child_two_fds(argv, pipefd);
	execute_cmd(argv[3], envp);
}

void	setup_child_one_fds(char **argv, int *pipefd)
{
	int	infile;

	infile = open(argv[1], O_RDONLY);
	if (infile == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		error_exit("Input file error");
	}
	dup2(infile, STDIN_FILENO);
	dup2(pipefd[1], STDOUT_FILENO);
	close(infile);
	close(pipefd[0]);
	close(pipefd[1]);
}

void	setup_child_two_fds(char **argv, int *pipefd)
{
	int	outfile;

	outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		error_exit("Output file error");
	}
	dup2(pipefd[0], STDIN_FILENO);
	dup2(outfile, STDOUT_FILENO);
	close(outfile);
	close(pipefd[0]);
	close(pipefd[1]);
}
