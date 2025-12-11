/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 12:19:51 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/14 12:19:53 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	export_key_only(t_env **envlist, char *arg)
{
	if (!is_valid_key(arg))
	{
		ft_fprintf(stderr, "export: `%s': not a valid identifier\n", arg);
		return (1);
	}
	set_env_list(envlist, arg, NULL, 0);
	return (0);
}

static int	process_args(t_env **envlist, char **args)
{
	int	i;
	int	status;
	int	ret;

	status = 0;
	i = 1;
	while (args[i])
	{
		if (ft_strchr(args[i], '='))
			ret = export_key_and_value(envlist, args[i]);
		else
			ret = export_key_only(envlist, args[i]);
		if (ret)
			status = 1;
		i++;
	}
	return (status);
}

int	ft_export(char **args, t_env **envlist)
{
	if (!args[1])
	{
		print_env_sorted(*envlist);
		return (0);
	}
	return (process_args(envlist, args));
}
