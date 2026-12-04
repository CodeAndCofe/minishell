/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_tools.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalaoui <asalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 19:46:10 by asalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 00:47:19 by asalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_stat(int status)
{
	static int	exit_status;

	if (status < 0)
		return (exit_status);
	else
		exit_status = status;
	return (status);
}

void	ft_sign(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

void	h_doc_handler(int signum)
{
	if (signum == SIGINT)
	{
		g_signal = 2;
		ioctl(STDIN_FILENO, TIOCSTI, "\n");
		ft_stat(1);
	}
}

int	ft_stat_signals(int status, t_list_p *p)
{
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
	{
		tcsetattr(STDIN_FILENO, TCSANOW, p->term);
		write(1, "Quit: 3\n", 8);
	}
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		tcsetattr(STDIN_FILENO, TCSANOW, p->term);
		write(1, "\n", 2);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
