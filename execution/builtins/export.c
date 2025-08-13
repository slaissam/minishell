
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 04:22:10 by slaissam          #+#    #+#             */
/*   Updated: 2025/06/07 04:22:10 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int is_valid_identifier(const char *str)
{
    if (!str || !*str || (!isalpha(*str) && *str != '_'))
        return 0;
        
    for (int i = 1; str[i]; i++) {
        if (!isalnum(str[i]) && str[i] != '_')
            return 0;
    }
    return 1;
}

int export_cmd(t_tools *tool, t_env *env)
{
    (void)env;
    
    if (!tool->args[1]) 
    {
        // Print all environment variables in sorted order
        return env_cmd(env);
    }

    for (int i = 1; tool->args[i]; i++) {
        char *arg = tool->args[i];
        char *equals = strchr(arg, '=');
        
        if (!equals) {
            // If no '=', just validate the name
            if (!is_valid_identifier(arg)) {
                ft_printf("minishell: export: `%s': not a valid identifier\n", arg);
                continue;
            }
            continue;  // Skip if no value to set
        }

        // Split into name and value
        *equals = '\0';  // Temporarily split string
        char *name = arg;
        char *value = equals + 1;

        if (!is_valid_identifier(name)) {
            ft_printf("minishell: export: `%s': not a valid identifier\n", arg);
            *equals = '=';  // Restore string
            continue;
        }

        // Set the environment variable
        if (setenv(name, value, 1) != 0) {
            ft_printf("minishell: export: error setting %s\n", name);
            *equals = '=';  // Restore string
            return 1;
        }
        *equals = '=';  // Restore string
    }
    return 0;
}

// Helper function to validate variable names

