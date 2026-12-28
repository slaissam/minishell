/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 04:21:38 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 04:21:38 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	exit_cmd(t_tools *tool)
{
	long	status;

	ft_printf("exit\n");
	if (!tool->args || !tool->args[1])
		exit(tool->exit_status);
	if (!is_numeric(tool->args[1]))
	{
		ft_printf("minishell: exit: %s: numeric argument required\n",
			tool->args[1]);
		exit(2);
	}
	if (tool->args[2])
	{
		ft_printf("minishell: exit: too many arguments\n");
		tool->exit_status = 1;
		return (1);
	}
	status = ft_atoi(tool->args[1]);
	exit((unsigned char)status);
	return (0);
}
