/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mid_child.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 00:49:23 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 11:05:17 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	pre_process_heredocs(t_list_p *list, t_env **env)
{
	t_files	*file;

	tcgetattr(0, list->term);
	while (list)
	{
		file = list->file;
		while (file)
		{
			if (file->type == HEREDOC)
			{
				file->heredoc_fd = herdoc_part(file->name, *env);
				tcsetattr(STDIN_FILENO, TCSANOW, list->term);
				if (file->heredoc_fd == -1 || file->heredoc_fd == -2)
					return (-1);
			}
			file = file->next;
		}
		list = list->next;
	}
	return (0);
}

void	close_fd(int fd[2])
{
	close(fd[0]);
	close(fd[1]);
}

void	ft_child_mid(t_pipe_g p, t_list_p *node)
{
	close(p.previous_pipe[0]);
	if (dup2(p.input_fd, 0) < 0)
	{
		close(p.input_fd);
		ft_perror("dup2 error");
		exit(ft_stat(1));
	}
	if (dup2(p.previous_pipe[1], 1) < 0)
	{
		close(p.previous_pipe[1]);
		ft_perror("dup2 error");
		exit(ft_stat(1));
	}
	close(p.input_fd);
	close(p.previous_pipe[1]);
	if (hand_red(node->file) < 0)
	{
		close(p.input_fd);
		close(p.previous_pipe[1]);
		exit(ft_stat(1));
	}
}

pid_t	mid_child(t_pipe_g p, t_list_p *node,
		t_exec_env *xenv, t_gc **gc_list)
{
	char	**argv;
	pid_t	pid;

	argv = get_cmd_args(node->words, gc_list);
	if (!argv[0])
		return (-1);
	pid = fork();
	if (pid < 0)
		return (ft_perror("fork"), (-1));
	if (pid == 0)
	{
		setup_exec_signals();
		if (hand_red(node->file) == -2)
			return (exit(1), -1);
		ft_child_mid(p, node);
		if (is_builtin(argv[0]))
		{
			exit(ft_stat(exec_builtin(argv, xenv->tenv, 1)));
		}
		get_cmd_and_exec(p, argv, *xenv, gc_list);
	}
	else
		signal(SIGINT, SIG_IGN);
	return (pid);
}
