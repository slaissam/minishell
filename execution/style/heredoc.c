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

#ifndef _DEFAULT_SOURCE
# define _DEFAULT_SOURCE
#endif

#include "../../includes/minishell.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>

static int	write_heredoc_lines(int fd, char *delimiter)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	return (0);
}

static char	*create_heredoc(char *delimiter)
{
	int		fd;
	char	template[64];

	ft_strlcpy(template, "/tmp/.minishell_heredoc_XXXXXX",
		sizeof(template));
	fd = mkstemp(template);
	if (fd < 0)
	{
		perror("heredoc");
		return (NULL);
	}
	write_heredoc_lines(fd, delimiter);
	close(fd);
	return (ft_strdup(template));
}

static void	cleanup_heredocs(t_pipeline *pipeline)
{
	t_pipeline_command	*cmd;
	t_redir				*redir;

	cmd = pipeline->commands;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == TOKEN_HEREDOC && redir->file
				&& ft_strncmp(redir->file, "/tmp/.minishell_heredoc_", 24) == 0
				&& access(redir->file, F_OK) == 0)
				unlink(redir->file);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
}

int	setup_heredocs(t_pipeline *pipeline)
{
	t_pipeline_command	*cmd;
	t_redir				*redir;
	char				*filename;

	cmd = pipeline->commands;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == TOKEN_HEREDOC)
			{
				filename = create_heredoc(redir->file);
				if (!filename)
					return (cleanup_heredocs(pipeline), 1);
				free(redir->file);
				redir->file = filename;
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (0);
}
