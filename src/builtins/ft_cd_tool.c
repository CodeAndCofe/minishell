/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd_tool.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 17:38:20 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 15:36:37 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_env	*ft_check_var(char *str, t_env *env)
{
	if (!str || !env)
		return (NULL);
	while (env)
	{
		if (!ft_strcmp(env->key, str))
			return (env);
		env = env->next;
	}
	return (NULL);
}

void	update_existing_pwd(t_env *pwd_node, char *val_dup, char *pwd_dup)
{
	free(pwd_node->value);
	free(pwd_node->pwd);
	pwd_node->value = val_dup;
	pwd_node->pwd = pwd_dup;
}

void	create_new_pwd(t_env **env, char *val_dup, char *pwd_dup)
{
	t_env	*pwd_node;
	char	*pp;

	pp = ft_strdup("PWD");
	if (!pp)
	{
		free(val_dup);
		free(pwd_dup);
		return ;
	}
	pwd_node = creat_env(pp, val_dup);
	if (pwd_node)
	{
		free(pwd_node->pwd);
		pwd_node->pwd = pwd_dup;
		add_back_env(env, pwd_node);
		free(val_dup);
	}
	else
	{
		free(val_dup);
		free(pwd_dup);
		free(pp);
	}
}

void	update_pwd(t_env **env, const char *new_path)
{
	t_env	*pwd_node;
	char	*val_dup;
	char	*pwd_dup;

	if (!new_path || !env || !*env)
		return ;
	pwd_node = ft_check_var("PWD", *env);
	val_dup = ft_strdup(new_path);
	pwd_dup = ft_strdup(new_path);
	if (!val_dup || !pwd_dup)
	{
		free(val_dup);
		free(pwd_dup);
		return ;
	}
	if (pwd_node)
		update_existing_pwd(pwd_node, val_dup, pwd_dup);
	else
		create_new_pwd(env, val_dup, pwd_dup);
}

void	update_oldpwd(t_env **env, const char *old_path)
{
	t_env	*oldpwd_node;
	char	*path_dup;

	if (!old_path || !env || !*env)
		return ;
	oldpwd_node = ft_check_var("OLDPWD", *env);
	path_dup = ft_strdup(old_path);
	if (!path_dup)
		return ;
	if (oldpwd_node)
	{
		free(oldpwd_node->value);
		oldpwd_node->value = path_dup;
	}
	else
	{
		oldpwd_node = creat_env(ft_strdup("OLDPWD"), path_dup);
		if (oldpwd_node)
			add_back_env(env, oldpwd_node);
		free(path_dup);
	}
}
