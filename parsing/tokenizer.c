/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 10:35:00 by slaissam          #+#    #+#             */
/*   Updated: 2025/07/31 10:35:00 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

static int is_operator(char c)
{
    return (c == '|' || c == '<' || c == '>');
}

static int count_tokens(char *input)
{
    int count;
    int i;
    int in_quotes;
    char quote_char;

    count = 0;
    i = 0;
    in_quotes = 0;
    
    while (input[i])
    {
        while (is_space(input[i]))
            i++;
        if (!input[i])
            break;

        count++;
        if (is_operator(input[i]))
        {
            if (input[i] == input[i + 1])  // << or >>
                i++;
            i++;
            continue;
        }

        while (input[i] && (!is_space(input[i]) || in_quotes))
        {
            if (input[i] == '\'' || input[i] == '"')
            {
                if (!in_quotes)
                {
                    in_quotes = 1;
                    quote_char = input[i];
                }
                else if (input[i] == quote_char)
                    in_quotes = 0;
            }
            i++;
        }
    }
    return count;
}

static char *extract_token(char *input, int *pos)
{
    int start;
    int len;
    int in_quotes;
    char quote_char;
    char *token;

    while (is_space(input[*pos]))
        (*pos)++;

    if (is_operator(input[*pos]))
    {
        if (input[*pos] == input[*pos + 1])
            len = 2;
        else
            len = 1;
        token = ft_substr(input, *pos, len);
        *pos += len;
        return token;
    }

    start = *pos;
    len = 0;
    in_quotes = 0;

    while (input[*pos] && (!is_space(input[*pos]) || in_quotes))
    {
        if (input[*pos] == '\'' || input[*pos] == '"')
        {
            if (!in_quotes)
            {
                in_quotes = 1;
                quote_char = input[*pos];
            }
            else if (input[*pos] == quote_char)
                in_quotes = 0;
        }
        (*pos)++;
        len++;
    }

    return ft_substr(input, start, len);
}

char **tokenize_input(char *input)
{
    char **tokens;
    int token_count;
    int pos;
    int i;

    token_count = count_tokens(input);
    tokens = malloc(sizeof(char *) * (token_count + 1));
    if (!tokens)
        return NULL;

    pos = 0;
    i = 0;
    while (i < token_count)
    {
        tokens[i] = extract_token(input, &pos);
        if (!tokens[i])
        {
            free_str_array(tokens);
            return NULL;
        }
        i++;
    }
    tokens[i] = NULL;

    return tokens;
}

// Note: These functions are now defined in utils.c
