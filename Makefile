CC = cc
CFLAGS = -Werror -Wextra -Wall -g
SRC = ./parsing/env/env_cpy.c ./parsing/env/env_utils.c \
	./parsing/env/gestion_env.c ./minishell.c \
	./parsing/expand.c \
	./execution/builtins/env.c ./signals.c ./execution/builtins/exit.c \
	./ft_printf/ft_printf.c ./ft_printf/ft_printf_utils.c ./execution/builtins/echo.c \
	./execution/builtins/pwd.c ./execution/builtins/cd.c \
	./execution/builtins/export.c ./execution/builtins/unset.c \
	./execution/exec.c ./execution/execution.c ./execution/utils.c \
	./execution/style/pipeline.c ./execution/style/heredoc.c \
	./parsing/pipeline_parser.c ./parsing/tokenizer.c

OBJS = $(SRC:.c=.o)
NAME = minishell
LIBFT = libft/libft.a
LIBS = -lreadline -L/usr/lib

all: $(NAME)

$(NAME): $(OBJS)
	@$(MAKE) -C libft
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $@

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(MAKE) -C libft clean
	@rm -f $(OBJS)

fclean: clean
	@$(MAKE) -C libft fclean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
