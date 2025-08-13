/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 21:44:42 by shrimech          #+#    #+#             */
/*   Updated: 2025/08/06 13:58:27 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

t_tools *get_tool(t_tools *tools)
{
    static t_tools *save;
    if(tools)
        save = tools;
    return (save);
}

void sig_handler(int sig)
{
    (void)sig;

        rl_on_new_line();
        rl_replace_line("", 0);
        write(1, "\n", 1);
        rl_redisplay();
        get_tool(NULL)->exit_status = 130;
}

void signal_handler(void)
{
    // struct sigaction sa;
    signal(SIGQUIT,SIG_IGN);
    signal(SIGINT,sig_handler);
}
