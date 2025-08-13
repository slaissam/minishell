/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 08:14:40 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 08:14:40 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/execution.h"
#include <sys/wait.h>

#include "../includes/minishell.h"
#include "../libft/libft.h"
#include "../ft_printf/ft_printf.h"
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

static char *find_command_path(char *cmd, char **envp)
{
    char *path;
    char *dir;
    char *full_path;
    char *tmp;
    int i;

    if (cmd[0] == '/' || cmd[0] == '.')
        return (ft_strdup(cmd));

    i = 0;
    while (envp[i] && ft_strncmp(envp[i], "PATH=", 5))
        i++;
    if (!envp[i])
        return (NULL);

    path = ft_strdup(envp[i] + 5);
    dir = ft_strtok(path, ":");
    while (dir)
    {
        tmp = ft_strjoin(dir, "/");
        full_path = ft_strjoin(tmp, cmd);
        free(tmp);
        if (access(full_path, F_OK | X_OK) == 0)
        {
            free(path);
            return (full_path);
        }
        free(full_path);
        dir = ft_strtok(NULL, ":");
    }
    free(path);
    return (NULL);
}

int exec(t_tools *tool)
{
    pid_t pid;
    int status;
    char *cmd_path;

    if (!tool->args[0])
    {
        write(2, "No command entered.\n", 19);
        tool->exit_status = 1;
        return 1;
    }
    // Add command to history if it's not empty
    if (tool->av && *tool->av)
        add_history(tool->av);

    cmd_path = find_command_path(tool->args[0], tool->envp);
    if (!cmd_path)
    {
        ft_printf("minishell: %s: command not found\n", tool->args[0]);
        tool->exit_status = 127;
        return 127;
    }

    pid = fork();
    if (pid == -1)
    {
        perror("fork");
        free(cmd_path);
        return 1;
    }
    else if (pid == 0)
    {
        execve(cmd_path, tool->args, tool->envp);
        perror("execve");
        free(cmd_path);
        return (exit(EXIT_FAILURE) , EXIT_FAILURE);
    }

    free(cmd_path);
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    return 1;
}
