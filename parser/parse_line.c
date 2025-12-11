/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_line.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 15:59:56 by yseto             #+#    #+#             */
/*   Updated: 2025/10/07 18:46:04 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_pipeline	*set_pipeline(t_command **commands, int command_count)
{
	t_pipeline	*pipeline;

	pipeline = malloc(sizeof(t_pipeline));
	if (!pipeline)
		return (NULL);
	pipeline->commands = commands;
	pipeline->command_count = command_count;
	return (pipeline);
}

t_command	**set_commands(const char *line, int *command_count, t_shell *shell)
{
	int			token_count;
	t_token		**tokens;
	t_command	**commands;

	token_count = 0;
	tokens = lexer(line, &token_count);
	if (!tokens)
		return (NULL);
	if (!check_syntax_errors(tokens, token_count))
	{
		shell->last_status = 2;
		free_tokens(tokens, token_count);
		return (NULL);
	}
	commands = change_tokens_to_commands(tokens, &token_count, command_count,
			shell);
	free_tokens(tokens, token_count);
	return (commands);
}

t_pipeline	*parse_line(const char *line, t_shell *shell)
{
	t_pipeline	*pipeline;
	t_command	**commands;
	int			command_count;

	command_count = 0;
	commands = set_commands(line, &command_count, shell);
	if (!commands)
		return (NULL);
	pipeline = set_pipeline(commands, command_count);
	return (pipeline);
}
