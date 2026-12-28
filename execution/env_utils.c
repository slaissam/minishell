/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 19:02:33 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 19:02:33 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_env	*get_env_node(t_env *env, const char *name)
{
	while (env)
	{
		if (env->var && ft_strcmp(env->var, name) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_value(t_env *env, const char *name)
{
	t_env	*node;

	node = get_env_node(env, name);
	if (!node)
		return (NULL);
	return (node->value);
}

int	set_env_var(t_env **env, const char *name, const char *value)
{
	t_env	*node;
	char	*new_value;
	char	*new_name;

	if (!env || !name)
		return (1);
	node = get_env_node(*env, name);
	new_value = NULL;
	if (value)
	{
		new_value = ft_strdup(value);
		if (!new_value)
			return (1);
	}
	if (node)
	{
		if (value)
		{
			free(node->value);
			node->value = new_value;
		}
		return (0);
	}
	new_name = ft_strdup(name);
	if (!new_name)
		return (free(new_value), 1);
	node = ft_lstnew_env(new_name, new_value);
	if (!node)
		return (free(new_name), free(new_value), 1);
	ft_lstadd_back_env(env, node);
	return (0);
}

int	unset_env_var(t_env **env, const char *name)
{
	t_env	*cur;
	t_env	*prev;

	if (!env || !*env || !name)
		return (0);
	cur = *env;
	prev = NULL;
	while (cur)
	{
		if (cur->var && ft_strcmp(cur->var, name) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				*env = cur->next;
			free(cur->var);
			free(cur->value);
			free(cur);
			return (0);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

static int	env_count(t_env *env)
{
	int	count;

	count = 0;
	while (env)
	{
		if (env->var && env->value)
			count++;
		env = env->next;
	}
	return (count);
}

char	**env_to_envp(t_env *env)
{
	char	**envp;
	char	*tmp;
	int		i;

	envp = malloc(sizeof(char *) * (env_count(env) + 1));
	if (!envp)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->var && env->value)
		{
			tmp = ft_strjoin(env->var, "=");
			if (!tmp)
			{
				envp[i] = NULL;
				return (free_str_array(envp), NULL);
			}
			envp[i] = ft_strjoin(tmp, env->value);
			free(tmp);
			if (!envp[i])
				return (free_str_array(envp), NULL);
			i++;
		}
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}

void	free_envp(char **envp)
{
	free_str_array(envp);
}
