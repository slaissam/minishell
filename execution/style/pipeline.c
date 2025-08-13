/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 15:42:33 by slaissam          #+#    #+#             */
/*   Updated: 2025/08/03 15:42:33 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// New file: execution/pipeline.c
#include "../../includes/minishell.h"
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

static int setup_pipes(t_pipeline_command *cmd)
{
    int pipefd[2];

    if (cmd->next && pipe(pipefd) < 0)
    {
        perror("pipe");
        return 1;
    }

    if (cmd->next)
    {
        cmd->pipe_out = pipefd[1];
        cmd->next->pipe_in = pipefd[0];
    }

    return 0;
}

static int handle_redirections(t_redir *redirs)
{
    t_redir *current = redirs;
    int fd;

    while (current)
    {
        if (current->type == TOKEN_REDIR_IN)
        {
            fd = open(current->file, O_RDONLY);
            if (fd < 0)
            {
                perror(current->file);
                return 1;
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        else if (current->type == TOKEN_REDIR_OUT)
        {
            fd = open(current->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror(current->file);
                return 1;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        else if (current->type == TOKEN_APPEND)
        {
            fd = open(current->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0)
            {
                perror(current->file);
                return 1;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        // else if (current->type == TOKEN_HEREDOC)
        // {
        //     // Heredoc handling will be implemented separately
        //     // as it needs special handling before execution
        //     // fd = open(current->file, O_WRONLY | O_CREAT | O_APPEND , 0644);
        //     // if (fd < 0)
        //     // {
        //     //     perror(current->file);
        //     //     return 1;
        //     // }
        //     // dup2(fd, STDOUT_FILENO);
        //     // close(fd);
        // }
        current = current->next;
    }
    return 0;
}

static void close_pipes(t_pipeline_command *cmd)
{
    if (cmd->pipe_in != -1)
        close(cmd->pipe_in);
    if (cmd->pipe_out != -1)
        close(cmd->pipe_out);
}

static int execute_command(t_pipeline_command *cmd, t_env *env, t_tools *tools)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        // Child process
        if (cmd->pipe_in != -1)
        {
            dup2(cmd->pipe_in, STDIN_FILENO);
            close(cmd->pipe_in);
        }
        if (cmd->pipe_out != -1)
        {
            dup2(cmd->pipe_out, STDOUT_FILENO);
            close(cmd->pipe_out);
        }
        // Handle redirections
        if (handle_redirections(cmd->redirs))
            exit(1);

        // Execute command
        if (is_builtin(cmd->args[0]) != 0)
        {
            tools->args = cmd->args;
            exit(execute_builtin(tools, env));
        }
        else
        {
            tools->args = cmd->args;
            tools->exit_status = exec(tools);
            exit(tools->exit_status);
        }
    }

    // Parent process
    if (cmd->pipe_in != -1)
        close(cmd->pipe_in);
    if (cmd->pipe_out != -1)
        close(cmd->pipe_out);

    waitpid(pid, &status, 0);
    return WEXITSTATUS(status);
}

int execute_pipeline(t_pipeline *pipeline, t_env *env, t_tools *tools)
{
    t_pipeline_command *current = pipeline->commands;
    int last_status = 0;

    while (current)
    {
        if (setup_pipes(current))
            return 1;
        tools->args = current->args ;

        last_status = execute_command(current, env, tools);
        close_pipes(current);
        current = current->next;
    }

    return last_status;
}
