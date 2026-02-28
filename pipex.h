/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 23:08:48 by alnassar          #+#    #+#             */
/*   Updated: 2025/08/10 00:42:36 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdio.h> 
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <string.h>
# include <errno.h>

void	error_exit(char *message);
char	*find_path(char *cmd, char **envp);
char	**ft_split(char const *s, char c);
void	execute_cmd(char *argv, char **envp);
void	child_one(char **argv, char **envp, int *pipefd);
void	child_two(char **argv, char **envp, int *pipefd);
void	check_arguments(int argc);
void	create_processes(char **argv, char **envp, int *pipefd);
void	setup_child_one_fds(char **argv, int *pipefd);
void	setup_child_two_fds(char **argv, int *pipefd);
char	*get_env_path(char **envp);
char	*build_full_path(char *dir, char *cmd);
void	fill_words(char **result, char const *s, char c);
void	free_cmd(char **cmd);
void	free_paths(char **paths);
int		is_empty_command(char *cmd);

#endif