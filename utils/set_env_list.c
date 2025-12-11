/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_env_list.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yseto < yseto@student.42tokyo.jp Mail>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:10:25 by yseto             #+#    #+#             */
/*   Updated: 2025/10/02 17:22:10 by yseto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	overwrite_env_value(t_env *envlist, const char *key,
		const char *value, int overwrite)
{
	t_env	*current;

	current = envlist;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (overwrite)
			{
				free(current->value);
				current->value = ft_strdup(value);
				if (!current->value)
					return (perror("strdup"), 1);
			}
			return (1);
		}
		current = current->next;
	}
	return (0);
}

static int	add_new_env_node(t_env **envlist, const char *key,
		const char *value)
{
	t_env	*node;

	node = new_env_node(key, value);
	if (!node)
		return (perror("malloc"), 1);
	env_add_back(envlist, node);
	return (0);
}

int	set_env_list(t_env **envlist, const char *key, const char *value,
		int overwrite)
{
	if (!envlist)
		return (1);
	if (overwrite_env_value(*envlist, key, value, overwrite))
		return (0);
	return (add_new_env_node(envlist, key, value));
}

int	set_env_list_append(t_env **envlist, const char *key, const char *value)
{
	t_env	*current;
	char	*new_value;

	if (!envlist || !key || !value)
		return (1);
	current = *envlist;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (!current->value)
				new_value = ft_strdup(value);
			else
				new_value = ft_strjoin(current->value, value);
			if (!new_value)
				return (perror("malloc"), 1);
			free(current->value);
			current->value = new_value;
			return (0);
		}
		current = current->next;
	}
	return (add_new_env_node(envlist, key, value));
}
