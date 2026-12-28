/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 04:22:15 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 04:22:15 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	unset_cmd(t_tools *tool, t_env **env)
{
	int	i;
	int	status;

	status = 0;
	i = 1;
	while (tool->args && tool->args[i])
	{
		if (!is_valid_identifier(tool->args[i]))
		{
			ft_printf("minishell: unset: `%s': not a valid identifier\n",
				tool->args[i]);
			status = 1;
		}
		else
			unset_env_var(env, tool->args[i]);
		i++;
	}
	return (status);
}
