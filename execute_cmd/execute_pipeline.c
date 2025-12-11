/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 18:30:20 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/18 18:33:18 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	close_unused_pipe(int i, int n_pipes, int **pipes)
{
	if (i > 0 && pipes[i - 1][0] != -1)
	{
		close(pipes[i - 1][0]);
		pipes[i - 1][0] = -1;
	}
	if (i < n_pipes && pipes[i][1] != -1)
	{
		close(pipes[i][1]);
		pipes[i][1] = -1;
	}
}

static pid_t	*allocate_pids(int n_cmds, int **pipes, int n_pipes)
{
	pid_t	*pids;

	pids = malloc(sizeof(pid_t) * n_cmds);
	if (!pids)
	{
		perror("malloc");
		close_pipes_fds(pipes, n_pipes);
		free_pipes(pipes, n_pipes);
		return (NULL);
	}
	return (pids);
}

static void	execute_pipeline_commands(t_shell *shell, pid_t *pids, int **pipes)
{
	int	i;
	int	n_cmds;
	int	n_pipes;

	i = 0;
	n_cmds = shell->current_pipeline->command_count;
	n_pipes = n_cmds - 1;
	while (i < n_cmds)
	{
		execute_cmd(shell, i, pipes, pids);
		if (n_pipes > 0)
			close_unused_pipe(i, n_pipes, pipes);
		i++;
	}
}

int	execute_pipeline(t_shell *shell)
{
	int		n_cmds;
	int		n_pipes;
	int		**pipes;
	pid_t	*pids;

	pipes = NULL;
	handle_heredoc(shell);
	if (g_last_signal == SIGINT)
		return (shell->last_status);
	if (is_single_builtin(shell))
		return (execute_single_builtin(shell));
	n_cmds = shell->current_pipeline->command_count;
	n_pipes = n_cmds - 1;
	pipes = make_pipes(n_pipes);
	if (n_pipes > 0 && !pipes)
		return (1);
	pids = allocate_pids(n_cmds, pipes, n_pipes);
	if (!pids)
		return (1);
	execute_pipeline_commands(shell, pids, pipes);
	wait_children(pids, n_cmds, shell);
	free_all(shell, pipes, n_pipes, pids);
	return (shell->last_status);
}
