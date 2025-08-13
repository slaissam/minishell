/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 10:30:00 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 10:30:00 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static t_token_type get_token_type(char *str)
{
    if (!str)
        return TOKEN_WORD;
    if (!ft_strcmp(str, "|"))
        return TOKEN_PIPE;
    if (!ft_strcmp(str, "<"))
        return TOKEN_REDIR_IN;
    if (!ft_strcmp(str, ">"))
        return TOKEN_REDIR_OUT;
    if (!ft_strcmp(str, ">>"))
        return TOKEN_APPEND;
    if (!ft_strcmp(str, "<<"))
        return TOKEN_HEREDOC;
    return TOKEN_WORD;
}

static void add_redirection(t_pipeline_command *cmd, t_token_type type, char *file)
{
    t_redir *new_redir;
    t_redir *current;

    new_redir = malloc(sizeof(t_redir));
    if (!new_redir)
        return;

    new_redir->type = type;
    new_redir->file = ft_strdup(file);
    new_redir->next = NULL;

    if (!cmd->redirs)
        cmd->redirs = new_redir;
    else
    {
        current = cmd->redirs;
        while (current->next)
            current = current->next;
        current->next = new_redir;
    }
}

static t_pipeline_command *create_command(void)
{
    t_pipeline_command *cmd;

    cmd = malloc(sizeof(t_pipeline_command));
    if (!cmd)
        return NULL;

    cmd->args = NULL;
    cmd->redirs = NULL;
    cmd->pipe_in = -1;
    cmd->pipe_out = -1;
    cmd->next = NULL;
    return cmd;
}

static void add_arg(t_pipeline_command *cmd, char *arg)
{
    int i;
    char **new_args;

    if (!cmd->args)
    {
        cmd->args = malloc(sizeof(char *) * 2);
        cmd->args[0] = ft_strdup(arg);
        cmd->args[1] = NULL;
        return;
    }

    i = 0;
    while (cmd->args[i])
        i++;

    new_args = malloc(sizeof(char *) * (i + 2));
    i = 0;
    while (cmd->args[i])
    {
        new_args[i] = cmd->args[i];
        i++;
    }
    new_args[i] = ft_strdup(arg);
    new_args[i + 1] = NULL;

    free(cmd->args);
    cmd->args = new_args;
}

t_pipeline *parse_pipeline(char *input)
{
    t_pipeline *pipeline;
    t_pipeline_command *current_cmd;
    char **tokens;
    int i;
    t_token_type type;

    if (!input)
        return NULL;

    pipeline = malloc(sizeof(t_pipeline));
    if (!pipeline)
        return NULL;

    pipeline->commands = create_command();
    pipeline->pipe_count = 0;
    current_cmd = pipeline->commands;

    tokens = tokenize_input(input);  // You'll need to implement this
    if (!tokens)
    {
        free(pipeline);
        return NULL;
    }

    i = 0;
    while (tokens[i])
    {
        type = get_token_type(tokens[i]);
        if (type == TOKEN_PIPE)
        {
            pipeline->pipe_count++;
            current_cmd->next = create_command();
            current_cmd = current_cmd->next;
            i++;
            continue;
        }

        if (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT ||
            type == TOKEN_APPEND || type == TOKEN_HEREDOC)
        {
            if (tokens[i + 1])
            {
                add_redirection(current_cmd, type, tokens[i + 1]);
                i += 2;
            }
            else
                i++;
            continue;
        }

        add_arg(current_cmd, tokens[i]);
        i++;
    }

    free_str_array(tokens);
    return pipeline;
}
