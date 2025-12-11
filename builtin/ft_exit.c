/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 12:27:55 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/14 12:27:56 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_numeric(const char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[0] == '+' || str[0] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	ft_exit(char **args, t_shell *shell)
{
	int	status;

	if (shell->current_pipeline->command_count == 1)
		printf("exit\n");
	if (!args[1])
	{
		status = shell->last_status;
		free_shell(shell);
		exit(status);
	}
	if (!is_numeric(args[1]))
	{
		ft_fprintf(stderr, "exit: %s: numeric argument required\n", args[1]);
		free_shell(shell);
		exit(2);
	}
	if (args[2])
		return (ft_fprintf(stderr, "exit: too many arguments\n"), 1);
	status = ft_atoi(args[1]) % 256;
	if (status < 0)
		status += 256;
	free_shell(shell);
	exit(status);
}
