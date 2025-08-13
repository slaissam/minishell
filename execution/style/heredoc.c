/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 10:14:20 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 10:14:20 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <readline/readline.h>

static int create_heredoc(char *delimiter, int *fd)
{
    char *line;
    int temp_fd;
    static int heredoc_count = 0;
    char filename[32];

    // Create a unique filename for this heredoc
    sprintf(filename, "/tmp/.heredoc_%d", heredoc_count++);
    // open("/tmp/.heredoc_%d")
    temp_fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (temp_fd < 0)
        return 1;

    unlink(filename); // File will be deleted when closed

    while (1)
    {
        line = readline("> ");
        if (!line)
            break;

        if (strcmp(line, delimiter) == 0)
        {
            free(line);
            break;
        }

        write(temp_fd, line, strlen(line));
        write(temp_fd, "\n", 1);
        free(line);
    }

    *fd = temp_fd;
    return 0;
}

int setup_heredocs(t_pipeline *pipeline)
{
    t_pipeline_command *cmd = pipeline->commands;
    t_redir *redir;
    int fd;

    while (cmd)
    {
        redir = cmd->redirs;
        while (redir)
        {
            if (redir->type == TOKEN_HEREDOC)
            {
                if (create_heredoc(redir->file, &fd))
                    return 1;
                redir->type = TOKEN_REDIR_IN;
                free(redir->file);
                redir->file = ft_itoa(fd); // Store fd as string
            }
            redir = redir->next;
        }
        cmd = cmd->next;
    }
    return 0;
}
