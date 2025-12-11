/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 18:17:11 by yseto             #+#    #+#             */
/*   Updated: 2025/10/14 18:01:49 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int	cd_too_args_error(void)
{
	ft_fprintf(stderr, "cd: too many arguments\n");
	return (1);
}

static char	*cd_get_home(t_env *envlist)
{
	char	*home;

	home = get_env_value(envlist, "HOME");
	if (!home)
	{
		ft_fprintf(stderr, "cd: HOME not set\n");
		return (NULL);
	}
	return (home);
}

static int	failed_to_chdir(char *target)
{
	ft_fprintf(stderr, "cd: %s: %s\n", target, strerror(errno));
	free(target);
	return (1);
}

static char	*get_cd_target(char *args, t_env *envlist)
{
	char	*home;
	char	*oldpwd;

	if (!args || ft_strcmp(args, "~") == 0)
		return (ft_strdup(cd_get_home(envlist)));
	if (ft_strcmp(args, "-") == 0)
	{
		oldpwd = get_env_value(envlist, "OLDPWD");
		if (oldpwd)
			ft_printf("%s\n", oldpwd);
		return (ft_strdup(oldpwd));
	}
	if (args[0] == '~')
	{
		home = cd_get_home(envlist);
		if (!home)
			return (NULL);
		return (ft_strjoin(home, &args[1]));
	}
	return (ft_strdup(args));
}

int	ft_cd(char **argv, t_env *envlist)
{
	char	*target;
	char	*oldpwd;
	char	cwd[4096];
	int		argc;

	argc = 1;
	if (argv[argc] && ft_strcmp(argv[argc], "--") == 0)
		argc++;
	if (argv[argc] && argv[argc + 1])
		return (cd_too_args_error());
	if (!getcwd(cwd, sizeof(cwd)))
		return (perror("getcwd"), 1);
	oldpwd = ft_strdup(cwd);
	if (!oldpwd)
		return (perror("malloc"), 1);
	target = get_cd_target(argv[argc], envlist);
	if (!target)
		return (free(oldpwd), 1);
	if (chdir(target) != 0)
		return (free(oldpwd), failed_to_chdir(target));
	if (!getcwd(cwd, sizeof(cwd)))
		return (perror("getcwd"), free(oldpwd), free(target), 1);
	set_env_list(&envlist, "OLDPWD", oldpwd, 1);
	set_env_list(&envlist, "PWD", cwd, 1);
	return (free(target), free(oldpwd), 0);
}
