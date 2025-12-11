/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 18:57:04 by yseto             #+#    #+#             */
/*   Updated: 2025/10/18 17:49:51 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_last_signal;

static void	set_shell(t_shell *shell, char **envp)
{
	shell->env_list = copy_env(envp);
	shell->last_status = 0;
	shell->current_pipeline = NULL;
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	rl_catch_signals = 0;
	g_last_signal = 0;
	(void)argc;
	(void)argv;
	set_shell(&shell, envp);
	set_signal(SIGCTX_PARENT);
	execute_minishell(&shell);
	free_envlist(shell.env_list);
	return (shell.last_status);
}
