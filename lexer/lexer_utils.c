/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 11:03:09 by yseto             #+#    #+#             */
/*   Updated: 2025/10/04 14:11:38 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	**grow_token_array(t_token **tokens, int *capacity)
{
	size_t	old_size;
	size_t	new_size;

	old_size = sizeof(t_token *) * (*capacity);
	*capacity *= 2;
	new_size = sizeof(t_token *) * (*capacity);
	tokens = ft_realloc(tokens, old_size, new_size);
	if (!tokens)
		return (NULL);
	return (tokens);
}

int	skip_spaces(const char *line, int i)
{
	while (line[i] && isspace(line[i]))
		i++;
	return (i);
}
