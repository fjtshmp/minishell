/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:41:52 by yseto             #+#    #+#             */
/*   Updated: 2025/10/14 18:01:56 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(t_env *envlist)
{
	char	*pwd;
	char	cwd[4096];

	pwd = get_env_value(envlist, "PWD");
	if (!pwd)
	{
		if (!getcwd(cwd, sizeof(cwd)))
		{
			perror("pwd");
			return (1);
		}
		printf("%s\n", cwd);
	}
	else
		printf("%s\n", pwd);
	return (0);
}
