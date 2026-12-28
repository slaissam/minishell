/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:19:08 by shrimech          #+#    #+#             */
/*   Updated: 2025/08/06 22:08:34 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

volatile sig_atomic_t	g_signal_received = 0;

int	is_builtin(char *cmd)
{
	int		i;
	char	*builtins[8];

	if (!cmd)
		return (0);
	builtins[0] = "cd";
	builtins[1] = "pwd";
	builtins[2] = "echo";
	builtins[3] = "export";
	builtins[4] = "unset";
	builtins[5] = "env";
	builtins[6] = "exit";
	builtins[7] = NULL;
	i = 0;
	while (builtins[i])
	{
		if (ft_strcmp(builtins[i], cmd) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	execute_builtin(t_tools *tool, t_env **env)
{
	char	*cmd;

	if (!tool->args || !tool->args[0])
		return (1);
	cmd = tool->args[0];
	if (ft_strcmp(cmd, "echo") == 0)
		return (echo_cmd(tool));
	if (ft_strcmp(cmd, "cd") == 0)
		return (cd_cmd(tool, env));
	if (ft_strcmp(cmd, "pwd") == 0)
		return (pwd_cmd(tool));
	if (ft_strcmp(cmd, "export") == 0)
		return (export_cmd(tool, env));
	if (ft_strcmp(cmd, "unset") == 0)
		return (unset_cmd(tool, env));
	if (ft_strcmp(cmd, "env") == 0)
		return (env_cmd(*env));
	if (ft_strcmp(cmd, "exit") == 0)
		return (exit_cmd(tool));
	return (1);
}

static void	init_tools(t_tools *tools, char **envp)
{
	tools->args = NULL;
	tools->envp = envp;
	tools->av = NULL;
	tools->pwd[0] = '\0';
	tools->oldpwd = NULL;
	tools->exit_status = 0;
	get_tool(tools);
}

static int	handle_line(t_tools *tools, t_env **env)
{
	t_pipeline	*pipeline;

	if (!tools->av)
		return (0);
	if (tools->av[0] != '\0')
		add_history(tools->av);
	pipeline = parse_pipeline(tools->av);
	if (!pipeline)
		return (1);
	if (setup_heredocs(pipeline) == 0)
		tools->exit_status = execute_pipeline(pipeline, env, tools);
	else
		tools->exit_status = 1;
	free_pipeline(pipeline);
	return (1);
}

int	program_loop(char **envp, t_env **env, int ac)
{
	t_tools	tools;

	if (ac != 1)
	{
		write(2, "minishell: too many arguments\n", 30);
		return (1);
	}
	init_tools(&tools, envp);
	while (1)
	{
		tools.av = readline("minishell$ ");
		if (!tools.av)
		{
			ft_printf("exit\n");
			break ;
		}
		if (tools.av[0] == '\0')
		{
			free(tools.av);
			tools.av = NULL;
			continue ;
		}
		handle_line(&tools, env);
		free(tools.av);
		tools.av = NULL;
	}
	return (tools.exit_status);
}

int	main(int ac, char **av, char **env)
{
	t_env	*envp;
	int		status;

	(void)av;
	envp = convert_env(env);
	signal_handler();
	status = program_loop(env, &envp, ac);
	free_env(envp);
	return (status);
}
