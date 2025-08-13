/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtok.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 11:15:00 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 11:15:00 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char *g_next;

char *ft_strtok(char *str, const char *delim)
{
    char *token;

    if (str)
        g_next = str;
    else if (!g_next)
        return (NULL);

    // Skip leading delimiters
    while (*g_next && ft_strchr(delim, *g_next))
        g_next++;

    if (!*g_next)
    {
        g_next = NULL;
        return (NULL);
    }

    token = g_next;
    while (*g_next && !ft_strchr(delim, *g_next))
        g_next++;

    if (*g_next)
    {
        *g_next = '\0';
        g_next++;
    }
    else
        g_next = NULL;

    return (token);
}
