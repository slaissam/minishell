/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 12:00:00 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 12:00:00 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int is_var_char(char c)
{
    return (ft_isalnum(c) || c == '_');
}

static char *get_var_value(char *var_name)
{
    char *value;

    // if (ft_strcmp(var_name, "?") == 0)
    //     return (ft_itoa(g_exit_status));

    value = getenv(var_name);
    if (!value)
        return (ft_strdup(""));
    return (ft_strdup(value));
}

char *expand_variables(char *str, int in_quotes)
{
    char *result;
    char *var_name;
    char *var_value;
    int i;
    int j;
    int len;

    if (!str)
        return (NULL);

    result = malloc(4096); // Safe buffer size
    if (!result)
        return (NULL);

    i = 0;
    j = 0;
    while (str[i])
    {
        if (str[i] == '\'' && !in_quotes)
        {
            i++;
            while (str[i] && str[i] != '\'')
                result[j++] = str[i++];
            if (str[i])
                i++;
            continue;
        }
        if (str[i] == '$' && str[i + 1] && (ft_isalpha(str[i + 1]) || str[i + 1] == '_' || str[i + 1] == '?'))
        {
            i++;
            len = 0;
            while (str[i + len] && (is_var_char(str[i + len]) || (len == 0 && str[i] == '?')))
                len++;
            var_name = ft_substr(str, i, len);
            var_value = get_var_value(var_name);
            ft_strlcpy(result + j, var_value, 4096 - j);
            j += ft_strlen(var_value);
            free(var_name);
            free(var_value);
            i += len;
        }
        else
            result[j++] = str[i++];
    }
    result[j] = '\0';
    return (result);
}
