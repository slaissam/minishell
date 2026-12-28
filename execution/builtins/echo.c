/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 20:35:00 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/03 20:35:00 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_n_option(char *str)
{
	int	i;

	if (!str || str[0] != '-' || str[1] != 'n')
		return (0);
	i = 2;
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	echo_cmd(t_tools *tool)
{
	int	i;
	int	newline;

	i = 1;
	newline = 1;
	while (tool->args && tool->args[i] && is_n_option(tool->args[i]))
	{
		newline = 0;
		i++;
	}
	while (tool->args && tool->args[i])
	{
		if (ft_strcmp(tool->args[i], "$?") == 0)
			printf("%d", tool->exit_status);
		else
			printf("%s", tool->args[i]);
		if (tool->args[i + 1])
			printf(" ");
		i++;
	}
	if (newline)
		printf("\n");
	return (0);
}
