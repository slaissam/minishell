/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slaissam <slaissam@.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 11:51:51 by shrimech          #+#    #+#             */
/*   Updated: 2025/08/03 17:32:46 by slaissam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef PARSING_H
#define PARSING_H


typedef enum e_token_type
{
    TOKEN_WORD,
    TOKEN_PIPE,
    TOKEN_REDIR_IN,    // <
    TOKEN_REDIR_OUT,   // >
    TOKEN_APPEND,      // >>
    TOKEN_HEREDOC,     // <<
} t_token_type;

typedef struct s_redir
{
    t_token_type type;
    char *file;
    struct s_redir *next;
} t_redir;

typedef struct s_pipeline_command
{
    char **args;       // Command and its arguments
    t_redir *redirs;   // List of redirections
    int pipe_in;       // Input pipe fd
    int pipe_out;      // Output pipe fd
    struct s_pipeline_command *next;
} t_pipeline_command;

typedef struct s_pipeline
{
    t_pipeline_command *commands;    // Linked list of commands
    int pipe_count;        // Number of pipes
} t_pipeline;

typedef struct s_flags
{
    int ENTER_DOUBL;
    int ENTER_SINGL;
    int ONE_DOUBL;
    int ONE_SINGL;
    int CMD;
    int OPTION;
    int WORD;
    int R_RED;
    int L_RED;
    int HERDOC;
    int PIP;
}   t_flags;

typedef struct s_env
{
	char				*var;
	char				*value;
	struct s_env		*next;
}						t_env;

typedef struct s_command
{
    char    *word;
    int     flag;
    struct s_command *next;
}   t_command;

t_env	*convert_env(char **env);
char	**ft_split_env(char *env);
t_env	*ft_lstnew_env(char *var, char *value);
void	ft_lstadd_back_env(t_env **envp, t_env *new);
void	ft_lstadd_front_env(t_env **lst, t_env *new);
t_env	*ft_lstlast_env(t_env *lst);
t_command	*convert_cmd(char **splited);





// ------------   signals   -------------------------------------
void signal_handler(void);



#endif
