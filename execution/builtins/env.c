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

// int env_cmd(t_env *tool)
// {

//     if (tool->next != NULL)
//     {
//         printf("env: too many arguments\n");
//         return (1);
//     }
//     while (tool->next != NULL)
//     {
//         printf("%s=%s\n", tool->var,tool->value);
//         tool =  tool->next;
//     }
//     return (0);
// }

int env_cmd(t_env *env)
{
    if (!env)
    {
        ft_printf("minishell: env: environment not set\n");
        return 1;
    }

    t_env *current = env;
    while (current)
    {
        if (current->var && current->value)
            ft_printf("%s=%s\n", current->var, current->value);
        current = current->next;
    }
    return 0;
}
