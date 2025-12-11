
NAME = minishell

SRCS = \
	lexer/lexer.c \
	lexer/lexer_utils.c \
	lexer/parse_line_utils.c \
	lexer/parse_redirect_token.c \
	lexer/parse_word_token.c \
	\
	parser/change_tokens_to_commands.c \
	parser/check_syntax_errors.c \
	parser/check_syntax_errors_utils.c \
	parser/parse_line.c \
	parser/print_errors.c \
	parser/set_cmds.c \
	parser/set_cmds_utils.c \
	parser/str_append.c \
	\
	builtin/builtin_utils.c \
	builtin/execute_builtin.c \
	builtin/ft_cd.c \
	builtin/ft_echo.c \
	builtin/ft_env.c \
	builtin/ft_exit.c \
	builtin/ft_export.c \
	builtin/ft_export_utils.c \
	builtin/ft_pwd.c \
	builtin/ft_unset.c \
	builtin/is_builtin.c \
	\
	execute_cmd/convert_environ.c \
	execute_cmd/diagnose_path.c \
	execute_cmd/error_utils.c \
	execute_cmd/excute_heredoc.c \
	execute_cmd/execute_cmd.c \
	execute_cmd/execute_minishell.c \
	execute_cmd/execute_pipeline.c \
	execute_cmd/free_utils.c \
	execute_cmd/handle_heredoc.c \
	execute_cmd/make_pipes.c \
	execute_cmd/resolve_path.c \
	execute_cmd/set_command_fds.c \
	execute_cmd/set_signal.c \
	execute_cmd/wait_children.c \
	execute_cmd/main.c \
	\
	utils/copy_env.c \
	utils/expand_env.c \
	utils/expand_var.c \
	utils/free_shell.c \
	utils/free_shell_utils.c \
	utils/free_tokens.c \
	utils/ft_realloc.c \
	utils/get_env_value.c \
	utils/print_env_sorted.c \
	utils/set_env_list.c

OBJS = $(SRCS:.c=.o)



LIBFT_DIR = ./libft
LIBFT     = $(LIBFT_DIR)/libft.a



CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -I./includes -I$(LIBFT_DIR)/includes
LDFLAGS = -lreadline


.PHONY: all clean fclean re libft

all: libft $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -no-pie -o $(NAME) $(OBJS) -L$(LIBFT_DIR) -lft $(LDFLAGS)

libft:
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all
