
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:47 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 09:15:47 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int cd_cmd(t_tools *tool)
{
    char *path;
    char old_pwd[1024];

    if (!getcwd(old_pwd, sizeof(old_pwd)))
    {
        ft_printf("minishell: cd: error retrieving current directory\n");
        return 1;
    }

    // Handle cd with no args or cd ~
    if (!tool->args[1] || ft_strcmp(tool->args[1], "~") == 0)
    {
        path = getenv("HOME");
        if (!path)
        {
            ft_printf("minishell: cd: HOME not set\n");
            return 1;
        }
        // else (chdir())
    }
    // Handle cd -
    else if (ft_strcmp(tool->args[1], "-") == 0)
    {
        path = getenv("OLDPWD");
        if (!path)
        {
            ft_printf("minishell: cd: OLDPWD not set\n");
            return 1;
        }
        ft_printf("%s\n", path);
    }
    else
        path = tool->args[1];

    // Try to change directory
    if (chdir(path) != 0)
    {
        ft_printf("minishell: cd: %s: %s\n", path, strerror(errno));
        tool->exit_status = 1;
        return 1;
    }

    // Update PWD and OLDPWD
    tool->oldpwd = old_pwd;// setenv("OLDPWD", old_pwd, 1);
    printf("%s : old_pwd\n", tool->oldpwd);
    if (!getcwd(tool->pwd, sizeof(tool->pwd)))
        printf("%s current working dir\n", tool->pwd);            // setenv("PWD", tool->pwd, 1);
    else
    {
        tool->exit_status = 0;
        return 0;
    }
    // Try to change directory
    if (chdir(path) != 0)
    {
        ft_printf("minishell: cd: %s: %s\n", path, strerror(errno));
        return 1;
    }

    // Update PWD and OLDPWD
    if (!getcwd(tool->pwd, sizeof(tool->pwd))) {
        ft_printf("minishell: cd: error retrieving current directory\n");
        return 1;
    }

    // setenv("OLDPWD", old_pwd, 1);
    // setenv("PWD", tool->pwd, 1);
    tool->oldpwd = getenv("OLDPWD");
    if (!getcwd(tool->pwd, sizeof(tool->pwd)))
        printf("%s current working dir\n", tool->pwd);            // setenv("PWD", tool->pwd, 1);

    return 0;
}
