/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 15:45:49 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 12:21:03 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_cd_check(char **args, t_env **env, char **path)
{
	if (!(*env) || !(*env)->pwd)
		return (1);
	if (!args[1] || args[1][0] == '\0')
	{
		ft_putstr_fd("cd with only a relative or absolute path\n", 2);
		return (1);
	}
	if (!access(args[1], F_OK) && access(args[1], R_OK))
	{
		ft_putstr_fd("Permission denied\n", 2);
		return (1);
	}
	*path = args[1];
	return (0);
}

int	check_new(char **new_dir, char **current_pwd_shell)
{
	char	*s;

	if (!*new_dir)
	{
		ft_putstr_fd("cd: error retrieving current directory:\
 getcwd: cannot access parent directories: \n", 2);
		s = ft_strjoin(*current_pwd_shell, "/..");
		if (!s)
		{
			free(*current_pwd_shell);
			return (1);
		}
		*new_dir = s;
	}
	return (0);
}

int	ft_slash(char **new_dir, char **current_pwd_shell, int *flag, char **path)
{
	char	*last_slash;

	last_slash = ft_strrchr(*current_pwd_shell, '/');
	if (!last_slash || last_slash == *current_pwd_shell)
		*new_dir = ft_strdup("/");
	else
	{
		*new_dir = ft_strndup(*current_pwd_shell,
				last_slash - *current_pwd_shell);
		if (*new_dir[0] == '\0')
		{
			free(*new_dir);
			*new_dir = ft_strdup("/");
		}
	}
	*flag = 1;
	if (chdir(*new_dir) == -1)
	{
		handle_chdir_fail(*path);
		free(*current_pwd_shell);
		free(*new_dir);
		return (1);
	}
	return (0);
}

int	ft_chdir(char **new_dir, char **cur_pwd, int *flag, char **path)
{
	if (chdir(*path) == -1)
	{
		if (ft_strcmp(*path, "..") == 0
			&& ft_slash(new_dir, cur_pwd, flag, path) == 1)
			return (1);
		else
			return (handle_chdir_fail(*path), free(*cur_pwd), 1);
	}
	return (0);
}

int	ft_cd(char **args, t_env **env)
{
	t_cd	cd;

	(1) && (cd.path = NULL, cd.new_dir = NULL, cd.flag = 0);
	if (ft_cd_check(args, env, &cd.path))
		return (1);
	cd.cur_pwd = ft_strdup((*env)->pwd);
	if (!cd.cur_pwd)
		return (1);
	if (ft_chdir(&cd.new_dir, &cd.cur_pwd, &cd.flag, &cd.path))
		return (1);
	update_oldpwd(env, cd.cur_pwd);
	if (cd.flag == 0)
	{
		cd.new_dir = getcwd(NULL, 0);
		if (check_new(&cd.new_dir, &cd.cur_pwd))
			return (1);
	}
	if (cd.new_dir)
		(1) && (update_pwd(env, cd.new_dir),
			free((*env)->pwd), (*env)->pwd = ft_strdup(cd.new_dir));
	else
		ft_putstr_fd("cd: error\n", 2);
	return (free(cd.cur_pwd), free(cd.new_dir), (0));
}
