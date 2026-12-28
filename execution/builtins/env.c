/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 20:24:42 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/03 20:24:42 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	env_cmd(t_env *env)
{
	t_env	*current;

	current = env;
	while (current)
	{
		if (current->var && current->value)
			printf("%s=%s\n", current->var, current->value);
		current = current->next;
	}
	return (0);
}
