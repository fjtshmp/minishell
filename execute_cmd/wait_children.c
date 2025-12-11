/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait_children.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 17:24:14 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/18 18:32:35 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_signaled(int st, t_shell *sh, int *printed)
{
	int	sig;

	sh->last_status = 128 + WTERMSIG(st);
	if (*printed)
		return ;
	sig = WTERMSIG(st);
	if (sig == SIGINT)
		write(STDOUT_FILENO, "\n", 1);
	else if (sig == SIGQUIT)
		write(STDOUT_FILENO, "Quit (core dumped)\n", 19);
	*printed = 1;
}

static void	handle_wait_status(int st, t_shell *sh, int *printed)
{
	if (WIFEXITED(st))
		sh->last_status = WEXITSTATUS(st);
	else if (WIFSIGNALED(st))
		handle_signaled(st, sh, printed);
}

static void	wait_child(pid_t pid, t_shell *sh, int *printed)
{
	int	st;

	if (pid <= 0)
		return ;
	if (waitpid(pid, &st, 0) > 0)
		handle_wait_status(st, sh, printed);
}

void	wait_children(pid_t *pids, int n, t_shell *sh)
{
	int	i;
	int	printed;

	i = 0;
	printed = 0;
	while (i < n)
	{
		wait_child(pids[i], sh, &printed);
		i++;
	}
	set_signal(SIGCTX_PARENT);
}
