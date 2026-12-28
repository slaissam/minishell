/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:47 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 09:15:47 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*cd_target(t_tools *tool, t_env *env)
{
	char	*path;

	if (!tool->args[1] || ft_strcmp(tool->args[1], "~") == 0)
	{
		path = get_env_value(env, "HOME");
		if (!path || !path[0])
			return (ft_printf("minishell: cd: HOME not set\n"), NULL);
		return (path);
	}
	if (ft_strcmp(tool->args[1], "-") == 0)
	{
		path = get_env_value(env, "OLDPWD");
		if (!path || !path[0])
			return (ft_printf("minishell: cd: OLDPWD not set\n"), NULL);
		printf("%s\n", path);
		return (path);
	}
	return (tool->args[1]);
}

int	cd_cmd(t_tools *tool, t_env **env)
{
	char	*path;
	char	old_pwd[1024];
	char	new_pwd[1024];

	if (!getcwd(old_pwd, sizeof(old_pwd)))
		old_pwd[0] = '\0';
	path = cd_target(tool, *env);
	if (!path)
		return (1);
	if (chdir(path) != 0)
	{
		ft_printf("minishell: cd: %s: %s\n", path, strerror(errno));
		return (1);
	}
	if (old_pwd[0] != '\0')
		set_env_var(env, "OLDPWD", old_pwd);
	if (getcwd(new_pwd, sizeof(new_pwd)))
	{
		set_env_var(env, "PWD", new_pwd);
		ft_strlcpy(tool->pwd, new_pwd, sizeof(tool->pwd));
	}
	else
		perror("cd: error retrieving current directory");
	tool->oldpwd = get_env_value(*env, "OLDPWD");
	return (0);
}
