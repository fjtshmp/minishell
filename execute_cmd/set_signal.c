/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_signal.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 17:24:26 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/17 16:13:09 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	sigint_handler_parent(int signo)
{
	(void)signo;
	g_last_signal = SIGINT;
	write(STDOUT_FILENO, "^C\n", 3);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

static void	sigint_handler_heredoc(int signo)
{
	(void)signo;
	g_last_signal = SIGINT;
	close(STDIN_FILENO);
	write(STDOUT_FILENO, "^C", 2);
}

static void	set_handler(int sig, void (*fn)(int), int flag)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = flag;
	sa.sa_handler = fn;
	sigaction(sig, &sa, NULL);
}

void	set_signal(t_sigctx ctx)
{
	if (ctx == SIGCTX_PARENT)
	{
		set_handler(SIGINT, sigint_handler_parent, 1);
		set_handler(SIGQUIT, SIG_IGN, 1);
	}
	else if (ctx == SIGCTX_EXEC)
	{
		set_handler(SIGINT, SIG_DFL, 1);
		set_handler(SIGQUIT, SIG_DFL, 1);
	}
	else if (ctx == SIGCTX_HEREDOC)
	{
		set_handler(SIGINT, sigint_handler_heredoc, 0);
		set_handler(SIGQUIT, SIG_IGN, 0);
	}
	else if (ctx == SIGCTX_PARENT_WAITHD)
	{
		set_handler(SIGINT, SIG_IGN, 1);
		set_handler(SIGQUIT, SIG_IGN, 1);
	}
}
