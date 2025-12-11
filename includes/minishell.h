/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:43:28 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/03 14:29:52 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _POSIX_C_SOURCE 200809L
# include "../libft/includes/libft.h"
# include <aio.h>
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>

# define MAX_ARGS 256
# define MAX_COMMANDS 256

extern volatile sig_atomic_t	g_last_signal;

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC
}								t_token_type;

typedef struct s_token
{
	char						*value;
	t_token_type				type;
}								t_token;

typedef enum e_sigctx
{
	SIGCTX_PARENT,
	SIGCTX_EXEC,
	SIGCTX_HEREDOC,
	SIGCTX_PARENT_WAITHD
}								t_sigctx;

typedef struct s_command
{
	char						**cmd;

	int							infile_count;
	char						**infile;
	int							*is_heredoc;
	int							*in_quotes;

	int							outfile_count;
	char						**outfile;
	int							*is_append;
}								t_command;

typedef struct s_pipeline
{
	t_command					**commands;
	int							command_count;
}								t_pipeline;

typedef struct s_env
{
	char						*key;
	char						*value;
	struct s_env				*next;
}								t_env;

typedef struct s_shell
{
	t_pipeline					*current_pipeline;
	t_env						*env_list;
	int							last_status;
	int							g_last_signal;
}								t_shell;

// execute_cmd
void							execute_minishell(t_shell *shell);
int								execute_pipeline(t_shell *shell);
int								handle_heredoc(t_shell *shell);
char							*execute_heredoc(char *delim, t_shell *shell,
									int is_quoted);
int								execute_single_builtin(t_shell *shell);
int								**make_pipes(int n_pipes);
void							close_pipes_fds(int **pipes, int size);
void							free_pipes(int **pipes, int size);
void							execute_cmd(t_shell *shell, int i, int **pipes,
									pid_t *pids);
void							set_signal(t_sigctx ctx);
void							set_command_fds(t_shell *sh, int i,
									int **pipes);
int								diagnose_path(const char *path);
char							*resolve_path(char *cmd, t_env *env_list);
char							**convert_env_to_environ(t_env *env);
void							wait_children(pid_t *pids, int n, t_shell *sh);
void							free_all(t_shell *sh, int **pipes, int n_pipes,
									pid_t *pids);
void							print_errno(const char *pfx, const char *name);
void							print_warning_if_eof(char *delim);
void							free_strv(char **strv);

// lexer
t_token							**lexer(const char *line, int *count);
t_token							*parse_redirect_token(const char *line,
									int *idx);
t_token							*parse_word_token(const char *line, int *i);
t_token							**grow_token_array(t_token **tokens,
									int *capacity);
int								skip_spaces(const char *line, int i);

// parser
t_pipeline						*parse_line(const char *line, t_shell *shell);
int								is_valid_quote(const char *str, int i);
int								is_space(char c);
t_command						*init_command(void);
bool							check_syntax_errors(t_token **tokens,
									int count);
void							print_syntax_error(const char *msg);
bool							is_redirect(t_token tok);
bool							is_pipe(t_token tok);
t_command						**change_tokens_to_commands(t_token **tokens,
									int *tok_count, int *cmd_count,
									t_shell *shell);
void							set_cmd(t_command *command,
									const char *token_value, int *idx,
									t_shell *shell);
void							set_heredoc(t_command *command,
									const char *token_value, int *idx);
void							set_append(t_command *command,
									const char *token_value, int *idx,
									t_shell *shell);
void							set_outfile(t_command *command,
									const char *token_value, int *idx,
									t_shell *shell);
void							set_infile(t_command *command,
									const char *token_value, int *idx,
									t_shell *shell);
int								count_cmd(char **cmd);
char							*remove_quotes(const char *str);
char							*remove_quotes_with_flag(const char *str,
									int *quoted);
char							*str_append_str(char *s, const char *append);
char							*str_append_char(char *s, char c);
char							*str_append_except_for_quotes(char *buff,
									char *str, int *i);
t_command						**set_commands(const char *line,
									int *command_count, t_shell *shell);

// built_in
int								is_builtin(const char *cmd);
int								is_single_builtin(t_shell *shell);
int								is_valid_key(const char *key);
void							execute_builtin(char **argv, t_shell *shell);
int								execute_single_builtin(t_shell *shell);
int								ft_cd(char **argv, t_env *envlist);
int								ft_echo(char **argv);
int								ft_env(t_env *envlist);
int								ft_exit(char **args, t_shell *shell);
int								export_key_and_value(t_env **envlist,
									char *arg);
int								ft_export(char **args, t_env **envlist);
int								ft_pwd(t_env *envlist);
int								ft_unset(char **args, t_env **envlist);

// utils
t_env							*new_env_node(const char *key,
									const char *value);
void							env_add_back(t_env **head, t_env *node);
int								env_add_from_string(t_env **head,
									const char *env_str);
t_env							*copy_env(char **envp);
char							*expand_env(const char *str, t_shell *shell);
int								set_env_list_append(t_env **envlist,
									const char *key, const char *value);
int								set_env_list(t_env **envlist, const char *key,
									const char *value, int overwrite);
char							*get_env_value(t_env *env, const char *key);
void							handle_normal_char(const char *str, int *i,
									char **buffer);
void							handle_dollar(const char *str, int *i,
									char **buffer, t_shell *shell);
void							handle_single_quote(const char *str, int *i,
									char **buffer);
void							handle_double_quote(const char *str, int *i,
									char **buffer, t_shell *shell);
char							*expand_env(const char *str, t_shell *shell);
char							*expand_var(const char *str, int *i,
									t_shell *shell);
char							*get_env_value(t_env *env, const char *key);
void							print_env_sorted(t_env *envlist);

void							free_str_array(char **arr, int count);
void							free_null_terminated_array(char **arr);
void							free_envlist(t_env *envlist);
void							free_command(t_command *cmd);
void							free_commands(t_command **commands,
									int command_count);
void							free_pipeline(t_pipeline *pipeline);
void							free_shell(t_shell *shell);
void							free_tokens(t_token **tokens, int token_count);

void							*ft_realloc(void *ptr, size_t old_size,
									size_t new_size);
#endif
