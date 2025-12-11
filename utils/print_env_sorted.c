/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env_sorted.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:54:44 by yseto             #+#    #+#             */
/*   Updated: 2025/10/14 12:26:05 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_env_nodes(t_env *envlist)
{
	int		count;
	t_env	*current;

	count = 0;
	current = envlist;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

static void	print_node(t_env *node)
{
	if (!node)
		return ;
	if (node->key && ft_strcmp(node->key, "_") == 0)
		return ;
	if (node->value)
		printf("declare -x %s=\"%s\"\n", node->key, node->value);
	else
		printf("declare -x %s\n", node->key);
}

static bool	is_already_printed(t_env *current, t_env **printed,
		int printed_count)
{
	int	i;

	i = 0;
	while (i < printed_count)
	{
		if (current == printed[i])
			return (true);
		i++;
	}
	return (false);
}

static t_env	*find_min_unprinted(t_env *envlist, t_env **printed,
		int printed_count)
{
	t_env	*current;
	t_env	*min;

	current = envlist;
	min = NULL;
	while (current)
	{
		if (!is_already_printed(current, printed, printed_count))
		{
			if (!min || ft_strcmp(current->key, min->key) < 0)
				min = current;
		}
		current = current->next;
	}
	return (min);
}

void	print_env_sorted(t_env *envlist)
{
	int		count;
	t_env	**printed;
	int		printed_count;
	t_env	*min;

	count = count_env_nodes(envlist);
	if (count == 0)
		return ;
	printed = malloc(sizeof(t_env *) * count);
	if (!printed)
		return ;
	printed_count = 0;
	while (printed_count < count)
	{
		min = find_min_unprinted(envlist, printed, printed_count);
		if (!min)
			break ;
		print_node(min);
		printed[printed_count++] = min;
	}
	free(printed);
}
