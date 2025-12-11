/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_cmds_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 17:23:20 by yseto             #+#    #+#             */
/*   Updated: 2025/10/16 15:52:59 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_cmd(char **cmd)
{
	int	count;

	count = 0;
	if (!cmd)
		return (0);
	while (cmd[count] != NULL)
		count++;
	return (count);
}

char	*remove_quotes(const char *str)
{
	int		i;
	char	*buffer;

	i = 0;
	buffer = malloc(1);
	if (!buffer)
		return (NULL);
	buffer[0] = '\0';
	while (str[i])
	{
		if (str[i] == '\'' && is_valid_quote(str, i))
			handle_single_quote(str, &i, &buffer);
		else if (str[i] == '"' && is_valid_quote(str, i))
			handle_double_quote(str, &i, &buffer, NULL);
		else
			handle_normal_char(str, &i, &buffer);
	}
	return (buffer);
}

char	*remove_quotes_with_flag(const char *str, int *quoted)
{
	int		i;
	char	*buffer;

	i = 0;
	buffer = malloc(1);
	if (!buffer)
		return (NULL);
	buffer[0] = '\0';
	while (str[i])
	{
		if (str[i] == '\'' && is_valid_quote(str, i))
		{
			*quoted = 1;
			handle_single_quote(str, &i, &buffer);
		}
		else if (str[i] == '"' && is_valid_quote(str, i))
		{
			*quoted = 1;
			handle_double_quote(str, &i, &buffer, NULL);
		}
		else
			handle_normal_char(str, &i, &buffer);
	}
	return (buffer);
}
