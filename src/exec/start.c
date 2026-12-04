/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 17:11:39 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 12:23:46 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_bui(t_list_p *tmp, t_gc **gc_list, t_exec_env xenv)
{
	char	**av;

	av = get_cmd_args(tmp->words, gc_list);
	if (!av)
		return (-1);
	if (is_builtin(tmp->words->cmd) && tmp->next == NULL)
	{
		ft_bltin_no_frk(tmp, av, &xenv);
		return (0);
	}
	return (-1);
}

long long	run_childrens(t_list_p *list,
	t_exec_env xenv, t_gc **gc_list)
{
	t_list_p	*tmp;
	t_pipe_g	p;
	long long	i;

	(1) && (i = 0, tmp = list);
	if (!tmp->words || !tmp)
		return (open_pre(list), 0);
	if (check_bui(tmp, gc_list, xenv) == 0)
		return (0);
	if (pipe(p.current_pipe) < 0)
		ft_perror("pipe");
	ft_first_child(p, list, &xenv, gc_list);
	close(p.current_pipe[1]);
	(1) && (p.input_fd = p.current_pipe[0], tmp = tmp->next);
	while (tmp && tmp->next)
	{
		if (pipe(p.previous_pipe) < 0)
			ft_perror("pipe");
		(1) && (mid_child(p, tmp, &xenv, gc_list), close(p.input_fd));
		(1) && (p.input_fd = p.previous_pipe[0], close(p.previous_pipe[1]));
		tmp = tmp->next;
	}
	if (tmp)
		i = ft_last_child(p, tmp, &xenv, gc_list);
	return (close(p.input_fd), i);
}

int	setup_execution(t_list_p *list, t_env **tenv, t_execution_data *data)
{
	data->xenv.tenv = tenv;
	data->i = 0;
	data->fds.fd_in = dup(STDIN_FILENO);
	data->fds.fd_out = dup(STDOUT_FILENO);
	if (data->fds.fd_in == -1 || data->fds.fd_out == -1)
	{
		perror("minishell: dup failed");
		return (-1);
	}
	if (pre_process_heredocs(list, tenv) < 0)
	{
		close(data->fds.fd_in);
		close(data->fds.fd_out);
		ft_stat(-1);
		return (-1);
	}
	ft_sign();
	return (0);
}

void	cleanup_execution(t_execution_data *data)
{
	if (dup2(data->fds.fd_in, STDIN_FILENO) == -1)
		perror("dup2");
	if (dup2(data->fds.fd_out, STDOUT_FILENO) == -1)
		perror("dup2");
	close(data->fds.fd_in);
	close(data->fds.fd_out);
	ft_stat(data->exit_code);
}

void	execution(t_list_p *list, t_env **tenv, t_gc **gc)
{
	t_execution_data	data;
	long long			k;

	if (!list)
		return ;
	if (setup_execution(list, tenv, &data) < 0)
		return ;
	k = run_childrens(list, data.xenv, gc);
	waitpid(k, &data.status, 0);
	while (wait(NULL) != -1)
		;
	data.exit_code = ft_stat_signals(data.status, list);
	if (list->words && is_builtin(list->words->cmd))
		data.exit_code = ft_stat(-1);
	cleanup_execution(&data);
}
