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

#include "../../includes/minishell.h"
#include <fcntl.h>

static int	setup_pipes(t_pipeline_command *cmd)
{
	int	pipefd[2];

	if (cmd->next && pipe(pipefd) < 0)
	{
		perror("pipe");
		return (1);
	}
	if (cmd->next)
	{
		cmd->pipe_out = pipefd[1];
		cmd->next->pipe_in = pipefd[0];
	}
	return (0);
}

static int	apply_redir_in(t_redir *redir)
{
	int	fd;

	fd = open(redir->file, O_RDONLY);
	if (fd < 0)
	{
		perror(redir->file);
		return (1);
	}
	dup2(fd, STDIN_FILENO);
	close(fd);
	if (redir->type == TOKEN_HEREDOC)
		unlink(redir->file);
	return (0);
}

static int	apply_redir_out(t_redir *redir)
{
	int	fd;
	int	flags;

	flags = O_WRONLY | O_CREAT | O_TRUNC;
	if (redir->type == TOKEN_APPEND)
		flags = O_WRONLY | O_CREAT | O_APPEND;
	fd = open(redir->file, flags, 0644);
	if (fd < 0)
	{
		perror(redir->file);
		return (1);
	}
	dup2(fd, STDOUT_FILENO);
	close(fd);
	return (0);
}

static int	handle_redirections(t_redir *redirs)
{
	t_redir	*current;

	current = redirs;
	while (current)
	{
		if (current->type == TOKEN_REDIR_IN || current->type == TOKEN_HEREDOC)
		{
			if (apply_redir_in(current))
				return (1);
		}
		else if (current->type == TOKEN_REDIR_OUT
			|| current->type == TOKEN_APPEND)
		{
			if (apply_redir_out(current))
				return (1);
		}
		current = current->next;
	}
	return (0);
}

static void	close_pipes(t_pipeline_command *cmd)
{
	if (cmd->pipe_in != -1)
		close(cmd->pipe_in);
	if (cmd->pipe_out != -1)
		close(cmd->pipe_out);
}

static void	child_exec(t_pipeline_command *cmd, t_env **env, t_tools *tools)
{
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
	if (handle_redirections(cmd->redirs))
		exit(1);
	if (!cmd->args || !cmd->args[0])
		exit(0);
	tools->args = cmd->args;
	if (is_builtin(cmd->args[0]))
		exit(execute_builtin(tools, env));
	exec_child_process(tools, *env);
}

static int	execute_command(t_pipeline_command *cmd, t_env **env,
		t_tools *tools)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
		child_exec(cmd, env, tools);
	close_pipes(cmd);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

static int	exec_single_builtin(t_pipeline_command *cmd, t_env **env,
		t_tools *tools)
{
	int	saved_in;
	int	saved_out;
	int	status;

	saved_in = dup(STDIN_FILENO);
	saved_out = dup(STDOUT_FILENO);
	if (handle_redirections(cmd->redirs))
	{
		fflush(stdout);
		fflush(stderr);
		dup2(saved_in, STDIN_FILENO);
		dup2(saved_out, STDOUT_FILENO);
		close(saved_in);
		close(saved_out);
		return (1);
	}
	tools->args = cmd->args;
	status = execute_builtin(tools, env);
	fflush(stdout);
	fflush(stderr);
	dup2(saved_in, STDIN_FILENO);
	dup2(saved_out, STDOUT_FILENO);
	close(saved_in);
	close(saved_out);
	return (status);
}

int	execute_pipeline(t_pipeline *pipeline, t_env **env, t_tools *tools)
{
	t_pipeline_command	*current;
	int					last_status;

	current = pipeline->commands;
	last_status = 0;
	if (pipeline->pipe_count == 0 && current && current->args
		&& current->args[0] && is_builtin(current->args[0]))
	{
		tools->args = current->args;
		last_status = exec_single_builtin(current, env, tools);
		tools->exit_status = last_status;
		return (last_status);
	}
	while (current)
	{
		if (setup_pipes(current))
			return (1);
		tools->args = current->args;
		last_status = execute_command(current, env, tools);
		current = current->next;
	}
	tools->exit_status = last_status;
	return (last_status);
}
