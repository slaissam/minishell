/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 19:02:33 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 19:02:33 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	free_str_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

void	free_redirs(t_redir *redirs)
{
	t_redir	*current;
	t_redir	*next;

	current = redirs;
	while (current)
	{
		next = current->next;
		free(current->file);
		free(current);
		current = next;
	}
}

void	free_pipeline_command(t_pipeline_command *cmd)
{
	if (!cmd)
		return ;
	free_str_array(cmd->args);
	free_redirs(cmd->redirs);
	free(cmd);
}

void	free_pipeline(t_pipeline *pipeline)
{
	t_pipeline_command	*current;
	t_pipeline_command	*next;

	if (!pipeline)
		return ;
	current = pipeline->commands;
	while (current)
	{
		next = current->next;
		free_pipeline_command(current);
		current = next;
	}
	free(pipeline);
}

void	free_env(t_env *env)
{
	t_env	*current;
	t_env	*next;

	current = env;
	while (current)
	{
		next = current->next;
		free(current->var);
		free(current->value);
		free(current);
		current = next;
	}
}
