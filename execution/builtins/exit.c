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

static int is_n_number(char *input)
{
    int i;

    i = 0;
    if (!input)
        return 1;
    if (input[i] == '-' || input[i] == '+')
        i++;
    while (input[i])
    {
        if (!ft_isdigit(input[i]))
            return 1;
        i++;
    }
    return 0;
}

int exit_cmd(t_tools *tool)
{
    // tool->args[0] = exit;

    // char **split;

    if (!tool->args[0])
        exit((ft_printf("exit\n"), 0));
    // split = ft_split(input, ' ');
    if (!tool->args)
        exit((ft_printf("exit\n"), tool->exit_status = 0 , 0));
    if (ft_strcmp(tool->args[1], "$?") == 0 && tool->args[2] == NULL)
    {
        printf("%d\n", tool->exit_status);
        get_tool(NULL)->exit_status = 0;        // exit(tool->exit_status);
    }
    else if (tool->args[1])
    {
        if (is_n_number(tool->args[1]))
        {
            ft_printf("exit\nminishell: exit: %s: numeric argument required\n", tool->args[1]);
            tool->exit_status = 2;
        }
        else if (tool->args[2])
        {
            ft_printf("exit\nminishell: exit: too many arguments\n");
            free_split(tool->args);
            return 1;
        }
        else
            tool->exit_status = ft_atoi(tool->args[1]);
    }
    ft_printf("exit");
    // printf("%d\n", tool->exit_status);
    free_split(tool->args);
    exit(tool->exit_status);
    return 0;
    // free_all();
}
