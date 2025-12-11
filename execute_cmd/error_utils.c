/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:47:20 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/14 11:17:50 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_errno(const char *pfx, const char *name)
{
	char	*msg1;
	char	*msg2;
	char	*msg3;
	char	*full;

	msg1 = ft_strjoin(pfx, ": ");
	msg2 = ft_strjoin(msg1, name);
	free(msg1);
	msg3 = ft_strjoin(msg2, ": ");
	free(msg2);
	full = ft_strjoin(msg3, strerror(errno));
	free(msg3);
	if (!full)
		return ;
	write(2, full, ft_strlen(full));
	free(full);
}

void	print_warning_if_eof(char *delim)
{
	if (g_last_signal != SIGINT)
	{
		ft_fprintf(stderr, "minishell: warning: here-document ");
		ft_fprintf(stderr, "delimited by end-of-file (wanted `%s')\n", delim);
	}
}
