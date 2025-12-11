/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   excute_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 15:47:58 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/17 16:15:17 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*heredoc_expand_env(const char *str, t_shell *shell)
{
	int		i;
	char	*buffer;

	i = 0;
	buffer = malloc(1);
	if (!buffer)
		return (NULL);
	buffer[0] = '\0';
	while (str[i])
	{
		if (str[i] == '$')
			handle_dollar(str, &i, &buffer, shell);
		else
			handle_normal_char(str, &i, &buffer);
	}
	return (buffer);
}

static char	*find_unique_heredoc_file(void)
{
	char	filename[256];
	int		i;
	char	*numstr;

	i = 0;
	while (1)
	{
		ft_strcpy(filename, "/tmp/heredoc_");
		numstr = ft_itoa(i);
		if (!numstr)
			return (NULL);
		ft_strcat(filename, numstr);
		free(numstr);
		strcat(filename, ".tmp");
		if (access(filename, F_OK) == -1)
		{
			return (ft_strdup(filename));
		}
		i++;
	}
	return (NULL);
}

static void	write_heredoc_line(int fd, char *line, int is_quoted,
		t_shell *shell)
{
	char	*expanded;
	char	*str_to_write;
	size_t	len;

	if (is_quoted)
		str_to_write = line;
	else
	{
		expanded = heredoc_expand_env(line, shell);
		if (!expanded)
			return ;
		str_to_write = expanded;
	}
	len = ft_strlen(str_to_write);
	write(fd, str_to_write, len);
	write(fd, "\n", 1);
	if (!is_quoted)
		free(expanded);
}

static void	process_heredoc_input(int fd, char *delim, int is_quoted,
		t_shell *shell)
{
	char	*line;
	int		saved_stdin;

	saved_stdin = dup(STDIN_FILENO);
	set_signal(SIGCTX_HEREDOC);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			print_warning_if_eof(delim);
			break ;
		}
		if (ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		write_heredoc_line(fd, line, is_quoted, shell);
		free(line);
	}
	dup2(saved_stdin, STDIN_FILENO);
	close(saved_stdin);
}

char	*execute_heredoc(char *delim, t_shell *shell, int is_quoted)
{
	int		fd;
	char	*filename;

	filename = find_unique_heredoc_file();
	if (!filename)
		return (NULL);
	fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if (fd < 0)
	{
		perror("open heredoc read");
		free(filename);
		return (NULL);
	}
	process_heredoc_input(fd, delim, is_quoted, shell);
	free(delim);
	close(fd);
	return (filename);
}
