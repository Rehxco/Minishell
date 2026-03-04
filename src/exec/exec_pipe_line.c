/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_line.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 16:56:27 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/04 14:29:39 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	wait_all_processes(t_shell *shell)
{
	int	i;
	int	status;

	i = 0;
	while (i < shell->pid_count)
	{
		waitpid(shell->pid_list[i], &status, 0);
		if (i == shell->pid_count - 1)
			handle_child_exit_status(shell, status);
		i++;
	}
}

void	setup_and_fork(t_shell *shell, t_cmd *tmp, t_pipes *pipes)
{
	pid_t	pid;

	if (tmp->next)
	{
		if (pipe(pipes->curr_pipe) == -1)
			ft_exit(1);
	}
	pid = fork();
	if (pid == 0)
	{
		set_sigint_default_child();
		exec_child(shell, tmp, pipes);
	}
	else if (pid > 0)
	{
		exec_parent(shell, tmp, pipes, pid);
	}
	else
		ft_exit(1);
}

void	exec_pipeline(t_shell *shell)
{
	t_cmd	*tmp;
	t_pipes	pipes;

	close(shell->saved_stdout);
	close(shell->saved_stdin);
	pipes.prev_pipe[0] = -1;
	pipes.prev_pipe[1] = -1;
	tmp = shell->cmds;
	shell->pid_count = 0;
	ignore_sigint();
	while (tmp)
	{
		setup_and_fork(shell, tmp, &pipes);
		tmp = tmp->next;
	}
	wait_all_processes(shell);
	set_sigint_handler_parent();
}
