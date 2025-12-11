/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_builtin.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 15:34:18 by yseto             #+#    #+#             */
/*   Updated: 2025/10/17 16:36:16 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_builtin(char **argv, t_shell *shell)
{
	int	status;

	status = 0;
	if (!argv || !argv[0])
		return ;
	else if (ft_strcmp(argv[0], "echo") == 0)
		status = ft_echo(argv);
	else if (ft_strcmp(argv[0], "cd") == 0)
		status = (ft_cd(argv, shell->env_list));
	else if (ft_strcmp(argv[0], "pwd") == 0)
		status = (ft_pwd(shell->env_list));
	else if (ft_strcmp(argv[0], "export") == 0)
		status = (ft_export(argv, &shell->env_list));
	else if (ft_strcmp(argv[0], "unset") == 0)
		status = (ft_unset(argv, &shell->env_list));
	else if (ft_strcmp(argv[0], "env") == 0)
		status = (ft_env(shell->env_list));
	else if (ft_strcmp(argv[0], "exit") == 0)
		status = (ft_exit(argv, shell));
	else
		return ;
	shell->last_status = status;
	return ;
}

int	is_single_builtin(t_shell *shell)
{
	t_command	*command;
	int			count;

	command = shell->current_pipeline->commands[0];
	count = shell->current_pipeline->command_count;
	if (count == 1 && is_builtin(command->cmd[0]))
		return (1);
	else
		return (0);
}

static void	reset_fds(int infd, int outfd)
{
	dup2(infd, STDIN_FILENO);
	dup2(outfd, STDOUT_FILENO);
	close(infd);
	close(outfd);
}

int	execute_single_builtin(t_shell *shell)
{
	t_command	*command;
	int			saved_infd;
	int			saved_outfd;

	saved_infd = dup(STDIN_FILENO);
	saved_outfd = dup(STDOUT_FILENO);
	command = shell->current_pipeline->commands[0];
	shell->last_status = 0;
	set_command_fds(shell, 0, NULL);
	if (shell->last_status == 1)
	{
		reset_fds(saved_infd, saved_outfd);
		free_pipeline(shell->current_pipeline);
		return (shell->last_status);
	}
	if (ft_strcmp(command->cmd[0], "exit") == 0)
		reset_fds(saved_infd, saved_outfd);
	execute_builtin(command->cmd, shell);
	reset_fds(saved_infd, saved_outfd);
	free_pipeline(shell->current_pipeline);
	return (shell->last_status);
}
