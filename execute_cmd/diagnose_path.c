/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diagnose_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 17:29:43 by shfujita          #+#    #+#             */
/*   Updated: 2025/10/12 17:43:27 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_file_existence(const char *path, struct stat *st)
{
	if (stat(path, st) == -1)
	{
		if (errno == ENOTDIR)
		{
			print_errno("minishell", path);
			return (126);
		}
		if (errno == ENOENT)
		{
			print_errno("minishell", path);
			return (127);
		}
		print_errno("minishell", path);
		return (126);
	}
	return (0);
}

static int	check_is_directory(const char *path, struct stat *st)
{
	if (S_ISDIR(st->st_mode))
	{
		print_errno("minishell", path);
		return (126);
	}
	return (0);
}

static int	check_executable_permission(const char *path)
{
	if (access(path, X_OK) == -1)
	{
		if (errno == EACCES)
		{
			print_errno("minishell", path);
			return (126);
		}
	}
	return (0);
}

int	diagnose_path(const char *path)
{
	struct stat	st;
	int			status;

	status = check_file_existence(path, &st);
	if (status != 0)
		return (status);
	status = check_is_directory(path, &st);
	if (status != 0)
		return (status);
	status = check_executable_permission(path);
	if (status != 0)
		return (status);
	return (0);
}
