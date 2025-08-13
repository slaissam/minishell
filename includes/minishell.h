/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:22:34 by shrimech          #+#    #+#             */
/*   Updated: 2025/08/03 17:32:04 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
#define MINISHELL_H

extern int g_signal_received;
// extern int g_exit_status;

#include "../libft/libft.h"
#include "../ft_printf/ft_printf.h"
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "parsing.h"
#include "execution.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

# ifndef O_RDONLY
#  define O_RDONLY 0
# endif
# ifndef O_WRONLY
#  define O_WRONLY 1
# endif
# ifndef O_RDWR
#  define O_RDWR 2
# endif
# ifndef O_CREAT
#  define O_CREAT 64
# endif
# ifndef O_TRUNC
#  define O_TRUNC 512
# endif
# ifndef O_APPEND
#  define O_APPEND 1024
# endif



/* flags pour indiquer le genre du mots
- 1 if command
- 2 if option
- 3 if pipe
- 4 if redirection
- 5 if a simple word
*/
#define COMM 1
#define OPTI 2
#define PIPE 3
#define REDI 4
#define WORD 5

char **tokenize_input(char *input);
void free_str_array(char **arr);

// Variable expansion functions
char *expand_variables(char *str, int in_quotes);
int ft_strcmp(const char *s1, const char *s2);

#endif
