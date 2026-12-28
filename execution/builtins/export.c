/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 04:22:10 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 04:22:10 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_valid_identifier(const char *str)
{
	int	i;

	if (!str || !str[0] || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static void	print_export(t_env *env)
{
	while (env)
	{
		if (env->var && env->value)
			printf("declare -x %s=\"%s\"\n", env->var, env->value);
		else if (env->var)
			printf("declare -x %s\n", env->var);
		env = env->next;
	}
}

static int	export_one(char *arg, t_env **env)
{
	char	*eq;
	char	*name;
	int		status;

	eq = ft_strchr(arg, '=');
	if (eq)
		name = ft_substr(arg, 0, eq - arg);
	else
		name = ft_strdup(arg);
	if (!name)
		return (1);
	if (!is_valid_identifier(name))
	{
		ft_printf("minishell: export: `%s': not a valid identifier\n", arg);
		free(name);
		return (1);
	}
	status = 0;
	if (eq)
		status = set_env_var(env, name, eq + 1);
	else if (!get_env_node(*env, name))
		status = set_env_var(env, name, NULL);
	free(name);
	return (status);
}

int	export_cmd(t_tools *tool, t_env **env)
{
	int	i;
	int	status;

	if (!tool->args[1])
	{
		print_export(*env);
		return (0);
	}
	i = 1;
	status = 0;
	while (tool->args[i])
	{
		if (export_one(tool->args[i], env) != 0)
			status = 1;
		i++;
	}
	return (status);
}
