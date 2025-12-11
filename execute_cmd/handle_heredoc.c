/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 16:47:40 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/17 16:11:29 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	add_heredoc_file(t_command *command, t_shell *shell)
{
	int	i;
	int	count;

	i = 0;
	count = command->infile_count;
	while (i < count)
	{
		if (g_last_signal == SIGINT)
		{
			shell->last_status = 130;
			return (0);
		}
		if (command->is_heredoc[i])
		{
			set_signal(SIGCTX_HEREDOC);
			command->infile[i] = execute_heredoc(command->infile[i], shell,
					command->in_quotes[i]);
		}
		set_signal(SIGCTX_PARENT);
		i++;
	}
	return (1);
}

int	handle_heredoc(t_shell *shell)
{
	int			i;
	int			count;
	t_command	**commands;

	i = 0;
	commands = shell->current_pipeline->commands;
	count = shell->current_pipeline->command_count;
	while (i < count)
	{
		if (!add_heredoc_file(commands[i], shell))
			return (0);
		i++;
	}
	return (1);
}
