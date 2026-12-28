/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 08:14:40 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 08:14:40 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <sys/wait.h>

static char	*join_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*full;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full = ft_strjoin(tmp, cmd);
	free(tmp);
	return (full);
}

static char	*find_command_path(char *cmd, t_env *env)
{
	char	*path;
	char	*dir;
	char	*full;
	char	*dup;

	if (!cmd || !cmd[0])
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path = get_env_value(env, "PATH");
	if (!path)
		return (NULL);
	dup = ft_strdup(path);
	if (!dup)
		return (NULL);
	dir = ft_strtok(dup, ":");
	while (dir)
	{
		full = join_path(dir, cmd);
		if (full && access(full, X_OK) == 0)
			return (free(dup), full);
		free(full);
		dir = ft_strtok(NULL, ":");
	}
	free(dup);
	return (NULL);
}

void	exec_child_process(t_tools *tool, t_env *env)
{
	char	*cmd_path;
	char	**envp;

	cmd_path = find_command_path(tool->args[0], env);
	if (!cmd_path)
	{
		ft_printf("minishell: %s: command not found\n", tool->args[0]);
		exit(127);
	}
	envp = env_to_envp(env);
	if (!envp)
	{
		free(cmd_path);
		exit(1);
	}
	execve(cmd_path, tool->args, envp);
	perror("execve");
	free(cmd_path);
	free_envp(envp);
	exit(126);
}
