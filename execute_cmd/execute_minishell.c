/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_minishell.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 17:13:02 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/16 18:48:14 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_minishell(t_shell *shell)
{
	char	*line;

	while (1)
	{
		line = readline("minishell> ");
		if (g_last_signal == SIGINT)
		{
			shell->last_status = 128 + SIGINT;
			g_last_signal = 0;
		}
		if (!line)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "exit\n", 5);
			break ;
		}
		if (line && *line)
			add_history(line);
		shell->current_pipeline = parse_line(line, shell);
		if (shell->current_pipeline)
			execute_pipeline(shell);
		free(line);
		shell->current_pipeline = NULL;
	}
	rl_clear_history();
}
