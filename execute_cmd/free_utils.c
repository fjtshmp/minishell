/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 17:55:51 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/18 17:49:56 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_all(t_shell *shell, int **pipes, int n_pipes, pid_t *pids)
{
	if (shell->current_pipeline)
		free_pipeline(shell->current_pipeline);
	if (pipes)
		free_pipes(pipes, n_pipes);
	if (pids)
		free(pids);
}
