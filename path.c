/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 23:39:34 by alnassar          #+#    #+#             */
/*   Updated: 2025/08/10 00:42:52 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	char	*env_path;
	char	*full_path;
	int		i;

	if (cmd[0] == '/')
		return (cmd);
	env_path = get_env_path(envp);
	if (!env_path)
		return (NULL);
	paths = ft_split(env_path, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		full_path = build_full_path(paths[i], cmd);
		if (full_path && access(full_path, X_OK) == 0)
			return (free_paths(paths), full_path);
		if (full_path)
			free(full_path);
		i++;
	}
	free_paths(paths);
	return (NULL);
}

char	*get_env_path(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

char	*build_full_path(char *dir, char *cmd)
{
	char	*full_path;
	int		len;

	len = strlen(dir) + strlen(cmd) + 2;
	full_path = malloc(len);
	if (!full_path)
		return (NULL);
	strcpy(full_path, dir);
	strcat(full_path, "/");
	strcat(full_path, cmd);
	return (full_path);
}

void	validate_and_prepare_command(char *argv, char ***cmd_ptr, char **envp)
{
	char	**cmd;
	char	*path;

	if (is_empty_command(argv))
	{
		write(2, "Command not found\n", 18);
		exit(127);
	}
	cmd = ft_split(argv, ' ');
	if (!cmd || !cmd[0])
	{
		if (cmd)
			free_cmd(cmd);
		write(2, "Command not found\n", 18);
		exit(127);
	}
	path = find_path(cmd[0], envp);
	if (!path)
	{
		free_cmd(cmd);
		write(2, "Command not found\n", 18);
		exit(127);
	}
	*cmd_ptr = cmd;
}

void	execute_cmd(char *argv, char **envp)
{
	char	**cmd;
	char	*path;

	validate_and_prepare_command(argv, &cmd, envp);
	path = find_path(cmd[0], envp);
	if (execve(path, cmd, envp) == -1)
	{
		free_cmd(cmd);
		if (path != cmd[0])
			free(path);
		error_exit("Execve failed");
	}
}
