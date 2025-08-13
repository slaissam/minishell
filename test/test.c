/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 14:48:40 by slaissam          #+#    #+#             */
/*   Updated: 2025/08/04 08:50:02 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int is_n_option(char *str)
{
    return (str && strcmp(str, "-n") == 0);
}

int echo_cmd(t_tools *tool)
{
    int i = 1;
    int newline = 1;

    while (tool->args[i] && is_n_option(tool->args[i]))
    {
        newline = 0;
        i++;
    }
    // if (ft_strcmp(tool->args[2], "$?") == 0)
    // {
    //     return exit_cmd(tool->args[1]);
    // }
    while (tool->args[i])
    {
        printf("%s", tool->args[i]);
        if (tool->args[i + 1])
            printf(" ");
        i++;
    }
    if (newline)
        printf("\n");

    return (0);
}

int main()
{
	t_tools *tool;
	// (void)av;
	// (void)ac;
	char *input = readline("~");
	tool->args = ft_split(input, ' ');

	if (ft_strcmp(tool->args[0], "echo") == 0)
	{
		if (ft_strcmp(tool->args[1],"$?") == 0)
			printf("%d\n", tool->exit_status);
		else if (echo_cmd(tool))
		{
			perror("%s");
			return 1;
		}
	}
	return 1;
}


