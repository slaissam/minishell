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

int g_signal_received = 0;


char    *get_prompt(void)
{
    char *prompt;

    prompt = ft_strjoin(ft_strjoin(getenv("USER"),"@"),getenv("DESKTOP_SESSION"));
    prompt = ft_strjoin(ft_strjoin(prompt,":>>"),getenv("PWD"));
    prompt = ft_strjoin(prompt,">>$");
    return(prompt);
}

int is_builtin(char *cmd)
{
    if (!cmd)
        return 0;

    char *built[] = {"cd", "pwd", "echo", "export", "unset", "env", "exit", NULL};
    int i = 0;

    while (built[i])
    {
        if (ft_strcmp(built[i], cmd) == 0)
            return 1;
        i++;
    }
    return 0;
}

int execute_builtin(t_tools *tool, t_env *env)
{
    char *cmd = tool->args[0];
    // printf ("ana hna %s \n", cmd);

    if (ft_strcmp(cmd, "echo") == 0)
        return echo_cmd(tool);
    else if (ft_strcmp(cmd, "cd") == 0)
        return cd_cmd(tool);
    else if (ft_strcmp(cmd, "pwd") == 0)
        return pwd_cmd(tool);
    else if (ft_strcmp(cmd, "export") == 0)
        return export_cmd(tool, env);
    else if (ft_strcmp(cmd, "unset") == 0)
        return unset_cmd(tool, env);
    else if (ft_strcmp(cmd, "env") == 0)
        return env_cmd(env);
    else if (ft_strcmp(cmd, "exit") == 0)
        return exit_cmd(tool);
    return 1;
}

int program_loop(char **env, t_env *envp, int ac)
{
    t_tools tools;
    t_pipeline *pipeline;

    get_tool(&tools);
    tools.envp = env;
    tools.oldpwd = getenv("OLDPWD");
    tools.pwd[0] = '\0';
    tools.exit_status = 0;

    if (ac != 1)
    {
        write(2, "Too many arguments\n", 18);
        return 1;
    }

    while (1)
    {
        tools.av = readline("minishell$ ");
        if (!tools.av)
            break;

        if (tools.av[0])
            add_history(tools.av);
        tools.args = ft_split(tools.av, ' ');
        if (is_builtin(tools.args[0]))
        {
            if (ft_strcmp(tools.args[0], "cd") == 0 )
                return cd_cmd(&tools);
            else if (ft_strcmp(tools.args[0], "exit") == 0 )
            {
                if (exit_cmd(&tools) == 0)
                {
                    // free_env(envp);
                    exit(tools.exit_status);
                }
            }
        }
        pipeline = parse_pipeline(tools.av); // You'll need to implement this
        if (!pipeline)
        {
            free(tools.av);
            continue;
        }
        // Setup heredocs before execution
        if (setup_heredocs(pipeline) == 0)
            tools.exit_status = execute_pipeline(pipeline, envp, &tools);
        free_pipeline(pipeline);
        free(tools.av);
    }
    return 0;
}

    // No need to free tools struct itself, as it's not dynamically allocated
int main(int ac,char **av, char **env)
{
    t_env *envp;
    // (void)ac;
    (void)av;
    envp = convert_env(env);
    // envp;
    signal_handler();
    if (program_loop(env, envp, ac) != 0)
        return 1;
    return 0;
}
