/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 16:46:42 by aferryat          #+#    #+#             */
/*   Updated: 2025/07/15 00:47:43 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

int	g_signal;

void	init_gc(t_collector *gc)
{
	rl_catch_signals = 0;
	g_signal = 0;
	gc->env = NULL;
	gc->pipes = NULL;
	gc->str = NULL;
	gc->list = NULL;
	gc->col = NULL;
}

int	ft_wrd_sz(t_word *lst)
{
	int		count;

	count = 0;
	while (lst != NULL)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

void	free_env_list(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = tmp;
	}
}

void	statement(t_collector	*gc, t_env	*tmp)
{
	struct termios	term;
	t_gc			*gc_list;
	t_list_p		*list;

	tcgetattr(STDIN_FILENO, &term);
	while (1)
	{
		list = lexer(tmp, gc);
		if (list == NULL)
			continue ;
		list->term = &term;
		gc_list = NULL;
		list->term = NULL;
		execution(list, &tmp, &gc_list);
		tcsetattr(STDIN_FILENO, TCSANOW, &term);
		if (gc_list)
			gc_free_all(&gc_list);
	}
}

int	main(int ac, char **av, char **envp)
{
	t_collector		*gc;
	t_env			*tmp;
	t_env			*nvm;
	char			*pwd;

	(void) ac;
	(void) av;
	is_tty();
	gc = malloc(sizeof(t_collector));
	if (gc == NULL)
		return (-1);
	init_gc(gc);
	tmp = init_env(envp);
	if (!tmp)
		return (free(gc), -1);
	nvm = malloc(sizeof(t_env));
	if (nvm == NULL)
		return (free_env(tmp), free(gc), 1);
	(1) && (nvm->key = empty_toke(), nvm->value = NULL);
	pwd = my_getenv(envp, "PWD");
	if (pwd == NULL)
		return (free(gc), free(nvm->key), free(nvm), free_env(tmp), 1);
	(1) && (nvm->pwd = pwd, nvm->next = tmp, gc->env = nvm, tmp = nvm);
	statement(gc, tmp);
	return (0);
}
