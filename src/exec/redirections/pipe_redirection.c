/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_redirection.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:26:44 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/04 12:27:18 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <limits.h>
#include <unistd.h>

int	has_out_redirection(t_cmd *cmd)
{
	t_redir	*r;

	r = cmd->redir;
	while (r)
	{
		if (r->type == REDIR_OUT || r->type == APPEND)
			return (1);
		r = r->next;
	}
	return (0);
}

int	has_in_redirection(t_cmd *cmd)
{
	t_redir	*r;

	r = cmd->redir;
	while (r)
	{
		if (r->type == REDIR_IN || r->type == HEREDOC)
			return (1);
		r = r->next;
	}
	return (0);
}

void	exec_child(t_shell *shell, t_cmd *cmd, t_pipes *pipes)
{
	if (cmd->redir)
		redirections(cmd, pipes);
	if (!has_in_redirection(cmd) && pipes->prev_pipe[0] != -1)
		dup2(pipes->prev_pipe[0], STDIN_FILENO);
	if (!has_out_redirection(cmd) && cmd->next && pipes->curr_pipe[1] != -1)
		dup2(pipes->curr_pipe[1], STDOUT_FILENO);
	close_pipe(pipes->prev_pipe);
	close_pipe(pipes->curr_pipe);
	if (is_builtin(cmd->args[0]))
		exec_builtins(shell, cmd);
	else
		exec_cmd(shell, cmd);
	ft_exit(1);
}

void	exec_parent(t_shell *shell, t_cmd *cmd, t_pipes *pipes, pid_t pid)
{
	shell->pid_list[shell->pid_count++] = pid;
	close_pipe(pipes->prev_pipe);
	if (cmd->next)
	{
		close_reset(&pipes->curr_pipe[1]);
		pipes->prev_pipe[0] = pipes->curr_pipe[0];
		pipes->prev_pipe[1] = -1;
	}
	else
	{
		close_pipe(pipes->curr_pipe);
		pipes->prev_pipe[0] = -1;
		pipes->prev_pipe[1] = -1;
	}
}
