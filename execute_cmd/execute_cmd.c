/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_cmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 16:10:37 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/18 18:35:52 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	execute_with_slash(t_command *cmd, char **environ)
{
	char	*path;
	int		status;

	path = cmd->cmd[0];
	status = diagnose_path(path);
	if (status != 0)
		exit(status);
	execve(path, cmd->cmd, environ);
	exit(status);
}

static void	execute_with_path_search(t_command *cmd, t_shell *sh,
		char **environ)
{
	char	*path;

	path = resolve_path(cmd->cmd[0], sh->env_list);
	if (!path)
	{
		ft_putstr_fd(cmd->cmd[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		exit(127);
	}
	execve(path, cmd->cmd, environ);
	exit(126);
}

static void	run_child_process(int i, int **pipes, t_shell *shell, pid_t *pids)
{
	char		**environ;
	t_command	*command;
	int			n_pipes;

	n_pipes = shell->current_pipeline->command_count - 1;
	environ = convert_env_to_environ(shell->env_list);
	command = shell->current_pipeline->commands[i];
	set_signal(SIGCTX_EXEC);
	set_command_fds(shell, i, pipes);
	if (!command->cmd || !command->cmd[0])
		exit(0);
	if (is_builtin(command->cmd[0]))
	{
		execute_builtin(command->cmd, shell);
		free_all(shell, pipes, n_pipes, pids);
		free_strv(environ);
		exit(shell->last_status);
	}
	else if (ft_strchr(command->cmd[0], '/'))
		execute_with_slash(command, environ);
	else
		execute_with_path_search(command, shell, environ);
}

void	execute_cmd(t_shell *shell, int i, int **pipes, pid_t *pids)
{
	pids[i] = fork();
	if (pids[i] < 0)
		return ;
	set_signal(SIGCTX_PARENT_WAITHD);
	if (pids[i] == 0)
		run_child_process(i, pipes, shell, pids);
}
