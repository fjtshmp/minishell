/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_command_fds.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 19:43:38 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/16 16:42:40 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_infile(int i, t_shell *shell)
{
	int			count;
	int			infd;
	char		*infile;
	t_command	*command;

	count = 0;
	command = shell->current_pipeline->commands[i];
	while (count < command->infile_count)
	{
		infile = command->infile[count];
		infd = open(infile, O_RDONLY);
		if (infd < 0)
		{
			print_errno("minishell", infile);
			return (-1);
		}
		count++;
	}
	return (infd);
}

static int	handle_outfile(t_command *cmd)
{
	int		outfd;
	int		count;
	int		flags;
	char	*outfile;

	outfd = -1;
	count = 0;
	while (count < cmd->outfile_count)
	{
		outfile = cmd->outfile[count];
		if (cmd->is_append[count])
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		outfd = open(outfile, flags, 0644);
		if (outfd < 0)
		{
			print_errno("minishell", outfile);
			return (-1);
		}
		count++;
	}
	return (outfd);
}

static int	set_infd(int i, int **pipes, t_shell *shell)
{
	t_command	*command;
	int			infd;

	infd = -1;
	command = shell->current_pipeline->commands[i];
	if (command->infile_count > 0)
		infd = handle_infile(i, shell);
	else if (i > 0)
		infd = pipes[i - 1][0];
	else
		return (1);
	if (infd >= 0)
	{
		if (dup2(infd, STDIN_FILENO) < 0)
		{
			close(infd);
			return (0);
		}
		close(infd);
	}
	return (infd);
}

static int	set_outfd(int i, int n_pipes, int **pipes, t_command *cmd)
{
	int	outfd;

	outfd = -1;
	if (cmd->outfile_count > 0)
		outfd = handle_outfile(cmd);
	else if (i < n_pipes)
		outfd = pipes[i][1];
	else
		return (1);
	if (outfd >= 0)
	{
		if (dup2(outfd, STDOUT_FILENO) < 0)
		{
			close(outfd);
			return (-1);
		}
		close(outfd);
	}
	return (outfd);
}

void	set_command_fds(t_shell *sh, int i, int **pipes)
{
	t_command	*cmd;
	int			n_pipes;

	cmd = sh->current_pipeline->commands[i];
	n_pipes = sh->current_pipeline->command_count - 1;
	if (set_infd(i, pipes, sh) < 0 || set_outfd(i, n_pipes, pipes, cmd) < 0)
	{
		write(2, "\n", 1);
		if (i == 0 && !pipes && is_builtin(cmd->cmd[0]))
		{
			sh->last_status = 1;
			return ;
		}
		exit(1);
	}
	if (pipes)
		close_pipes_fds(pipes, n_pipes);
}
