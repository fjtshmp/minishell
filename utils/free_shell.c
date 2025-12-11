/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 12:23:37 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/14 12:23:38 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_envlist(t_env *envlist)
{
	t_env	*current;
	t_env	*tmp;

	current = envlist;
	while (current)
	{
		tmp = current->next;
		if (current->key)
			free(current->key);
		if (current->value)
			free(current->value);
		free(current);
		current = tmp;
	}
}

void	free_command(t_command *cmd)
{
	if (!cmd)
		return ;
	if (cmd->cmd)
		free_null_terminated_array(cmd->cmd);
	if (cmd->infile)
		free_str_array(cmd->infile, cmd->infile_count);
	if (cmd->outfile)
		free_str_array(cmd->outfile, cmd->outfile_count);
	if (cmd->is_append)
		free(cmd->is_append);
	if (cmd->is_heredoc)
		free(cmd->is_heredoc);
	if (cmd->in_quotes)
		free(cmd->in_quotes);
	free(cmd);
}

void	free_commands(t_command **commands, int command_count)
{
	int	i;

	if (!commands)
		return ;
	i = 0;
	while (i < command_count)
	{
		if (commands[i])
			free_command(commands[i]);
		i++;
	}
	free(commands);
}

void	free_pipeline(t_pipeline *pipeline)
{
	if (!pipeline)
		return ;
	if (pipeline->commands)
		free_commands(pipeline->commands, pipeline->command_count);
	free(pipeline);
}

void	free_shell(t_shell *shell)
{
	if (!shell)
		return ;
	if (shell->current_pipeline)
		free_pipeline(shell->current_pipeline);
	if (shell->env_list)
		free_envlist(shell->env_list);
}
