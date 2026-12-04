/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_en.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:24:49 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 00:47:28 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

t_env	*add_shlvl(t_env *tmp)
{
	t_env	*shlvl;
	char	*dushlvl;

	dushlvl = ft_strdup("1");
	shlvl = creat_env(ft_strdup("SHLVL"), dushlvl);
	if (tmp)
		tmp->next = shlvl;
	free(dushlvl);
	return (shlvl);
}

t_env	*add_path(t_env *tmp)
{
	t_env	*path;
	char	*dupath;

	dupath = ft_strdup("/usr/bin:/bin:/usr/sbin:/sbin");
	path = creat_env(ft_strdup("PATH"), dupath);
	if (tmp)
		tmp->next = path;
	free(dupath);
	return (path);
}

t_env	*init_default_env(void)
{
	t_env	*env;
	t_env	*tmp;
	char	cwd[1024];
	char	*dupcwd;

	env = NULL;
	tmp = NULL;
	dupcwd = NULL;
	getcwd(cwd, sizeof(cwd));
	dupcwd = ft_strdup(cwd);
	env = creat_env(ft_strdup("PWD"), dupcwd);
	tmp = env;
	free(dupcwd);
	return (env);
}

int	init_pwd_field(t_env *env, char *key, char *value)
{
	if (ft_strcmp(key, "PWD") == 0)
	{
		if (value != NULL)
			env->pwd = ft_strdup(value);
		else
			env->pwd = ft_strdup("");
		if (!env->pwd)
		{
			free(env->value);
			free(env->key);
			free(env);
			return (0);
		}
	}
	else
	{
		env->pwd = NULL;
	}
	return (1);
}

void	is_tty(void)
{
	if (!isatty(0) || !isatty(1) || !isatty(2))
	{
		ft_putstr_fd("ERROR \n", 2);
		exit(1);
	}
}
