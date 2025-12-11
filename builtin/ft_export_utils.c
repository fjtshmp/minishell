/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yseto < yseto@student.42tokyo.jp Mail>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:43:20 by yseto             #+#    #+#             */
/*   Updated: 2025/10/13 19:04:06 by yseto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_append_mode(char *eq)
{
	return (eq && *(eq - 1) == '+');
}

static void	restore_arg(char *eq, int append)
{
	if (append)
		*(eq - 1) = '+';
	else
		*eq = '=';
}

static void	split_key_value(char *arg, char **key, char **value, int *append)
{
	char	*eq;

	eq = ft_strchr(arg, '=');
	*append = 0;
	if (!eq)
	{
		*key = arg;
		*value = NULL;
		return ;
	}
	if (is_append_mode(eq))
	{
		*append = 1;
		*(eq - 1) = '\0';
	}
	else
		*eq = '\0';
	*key = arg;
	*value = eq + 1;
}

static int	validate_and_set_env(t_env **envlist, char *key, char *value,
		int append)
{
	if (!is_valid_key(key))
	{
		ft_fprintf(stderr, "export: `%s': not a valid identifier\n", key);
		return (1);
	}
	if (append)
		set_env_list_append(envlist, key, value);
	else
		set_env_list(envlist, key, value, 1);
	return (0);
}

int	export_key_and_value(t_env **envlist, char *arg)
{
	char	*eq;
	char	*key;
	char	*value;
	int		append;
	int		ret;

	eq = ft_strchr(arg, '=');
	if (!eq)
		return (0);
	split_key_value(arg, &key, &value, &append);
	ret = validate_and_set_env(envlist, key, value, append);
	restore_arg(eq, append);
	return (ret);
}
