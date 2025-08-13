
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

int unset_cmd(t_tools *tool, t_env *env)
{
    (void)env;
    int status = 0;

    if (!tool->args[1]) {
        ft_printf("minishell: unset: not enough arguments\n");
        return 1;
    }

    for (int i = 1; tool->args[i]; i++) {
        if (!is_valid_identifier(tool->args[i])) {
            ft_printf("minishell: unset: `%s': not a valid identifier\n", tool->args[i]);
            status = 1;
            continue;
        }

        if (unsetenv(tool->args[i]) != 0) {
            ft_printf("minishell: unset: error unsetting %s\n", tool->args[i]);
            status = 1;
        }
    }
    
    return status;
}
