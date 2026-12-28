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
# define MINISHELL_H

# include "../libft/libft.h"
# include "../ft_printf/ft_printf.h"
# include "parsing.h"
# include "execution.h"
# include <errno.h>
# include <string.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <dirent.h>
# include <readline/readline.h>
# include <readline/history.h>

extern volatile sig_atomic_t	g_signal_received;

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

# define COMM 1
# define OPTI 2
# define PIPE 3
# define REDI 4
# define WORD 5

char	**tokenize_input(char *input);
int		ft_strcmp(const char *s1, const char *s2);

#endif
