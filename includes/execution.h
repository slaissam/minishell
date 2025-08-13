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
#define EXECUTION_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "parsing.h"

typedef struct s_tools
{
    char **args;
    char **envp;
    char *av;
    char pwd[1024];
    char *oldpwd;
    int exit_status;
} t_tools;

// Memory management function declarations
void free_pipeline_command(t_pipeline_command *cmd);
void free_simple_command(t_command *cmd);
void free_pipeline(t_pipeline *pipeline);
void free_str_array(char **arr);
void free_redirs(t_redir *redirs);
void free_split(char **r);
void free_env(t_env *env);

// Utility function declarations
int is_valid_identifier(const char *str);

// Builtin commands
int env_cmd(t_env *env);
int echo_cmd(t_tools *tool);
int pwd_cmd(t_tools *tool);
int cd_cmd(t_tools *tool);
int export_cmd(t_tools *tool, t_env *env);
int unset_cmd(t_tools *tool, t_env *env);
int exit_cmd(t_tools *tool);

// String manipulation
char **ft_split(char *s, char c);
int exec(t_tools *tool);
int execute_builtin(t_tools *tool, t_env *env);
int is_builtin(char *cmd);
void signal_handler(void);
int setup_heredocs(t_pipeline *pipeline);
int execute_pipeline(t_pipeline *pipeline, t_env *env, t_tools *tools);
t_pipeline *parse_pipeline(char *input);  // You'll need to implement this
int is_valid_identifier(const char *str);  // Add to a utils file
void free_pipeline_command(t_pipeline_command *cmd);
void free_pipeline(t_pipeline *pipeline);
void free_str_array(char **arr);
void free_redirs(t_redir *redirs);
void free_split(char **r);
t_tools *get_tool(t_tools *tools);
#endif
