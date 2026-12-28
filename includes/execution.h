/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:21:16 by shrimech          #+#    #+#             */
/*   Updated: 2025/08/06 13:55:13 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "parsing.h"

typedef struct s_tools
{
	char	**args;
	char	**envp;
	char	*av;
	char	pwd[1024];
	char	*oldpwd;
	int		exit_status;
}	t_tools;

/* memory */
void	free_pipeline_command(t_pipeline_command *cmd);
void	free_pipeline(t_pipeline *pipeline);
void	free_str_array(char **arr);
void	free_redirs(t_redir *redirs);
void	free_env(t_env *env);

/* env helpers */
t_env	*get_env_node(t_env *env, const char *name);
char	*get_env_value(t_env *env, const char *name);
int		set_env_var(t_env **env, const char *name, const char *value);
int		unset_env_var(t_env **env, const char *name);
char	**env_to_envp(t_env *env);
void	free_envp(char **envp);

/* builtins */
int		is_valid_identifier(const char *str);
int		env_cmd(t_env *env);
int		echo_cmd(t_tools *tool);
int		pwd_cmd(t_tools *tool);
int		cd_cmd(t_tools *tool, t_env **env);
int		export_cmd(t_tools *tool, t_env **env);
int		unset_cmd(t_tools *tool, t_env **env);
int		exit_cmd(t_tools *tool);

/* execution */
void	exec_child_process(t_tools *tool, t_env *env);
int		execute_builtin(t_tools *tool, t_env **env);
int		is_builtin(char *cmd);
void	signal_handler(void);
int		setup_heredocs(t_pipeline *pipeline);
int		execute_pipeline(t_pipeline *pipeline, t_env **env, t_tools *tools);
t_pipeline	*parse_pipeline(char *input);
t_tools	*get_tool(t_tools *tools);

#endif
