/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_handled2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:18:13 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/06 22:29:42 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	join_existing_value(char *str, t_env *new)
{
	char	*equal_sign;
	char	*value_part;
	char	*joined;

	equal_sign = ft_strchr(str, '=');
	value_part = ft_strdup(equal_sign + 1);
	joined = ft_strjoin(new->value, value_part);
	free(value_part);
	free(new->value);
	new->value = joined;
}

void	value_join(char **sp, char *str, t_env *new, t_env **env)
{
	char	*key;
	char	*value;

	key = ft_substr(sp[0], 0, ft_strlen(sp[0]) - 1);
	if (compare_var(key, *env))
	{
		new = compare_var(key, *env);
		free(key);
		if (!new->value)
			new->value = ft_strdup(ft_strchr(str, '='));
		else
			join_existing_value(str, new);
		return ;
	}
	value = ft_strdup(ft_strchr(str, '=') + 1);
	new = lstnew_env(ft_strdup(key), value);
	free(value);
	add_back_env(env, new);
	free(key);
}

t_env	*creat_env(char *key, char *value)
{
	t_env	*env;

	if (!key)
		return (NULL);
	env = malloc(sizeof(t_env));
	if (!env)
		return (NULL);
	env->key = key;
	env->pwd = NULL;
	if (value != NULL)
		env->value = ft_strdup(value);
	else
		env->value = ft_strdup("");
	if (!env->value)
	{
		free(key);
		free(env);
		return (NULL);
	}
	if (!init_pwd_field(env, key, value))
		return (NULL);
	env->next = NULL;
	return (env);
}

t_env	*handle_pwd(t_env *head)
{
	t_env	*pwd_node;
	char	*cwd;

	pwd_node = ft_check_var("PWD", head);
	if (pwd_node)
	{
		if (pwd_node->pwd)
			free(pwd_node->pwd);
		pwd_node->pwd = ft_strdup(pwd_node->value);
		if (!pwd_node->pwd)
			return (NULL);
	}
	else
	{
		cwd = getcwd(NULL, 0);
		if (cwd)
		{
			pwd_node = creat_env(ft_strdup("PWD"), cwd);
			if (pwd_node)
				add_back_env(&head, pwd_node);
			free(cwd);
		}
	}
	return (head);
}
