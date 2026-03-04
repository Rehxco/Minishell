/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:25:01 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/04 13:21:36 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static void	ft_exit_redirections(int exit_code, t_cmd *cmd, t_pipes *pipes)
{
	write(2, "minishell: ", 12);
	perror(cmd->redir->namefile);
	if (pipes)
		close_pipe(pipes->curr_pipe);
	ft_exit(exit_code);
}

static void	apply_in(t_cmd *cmd, t_redir *r, t_pipes *pipes)
{
	int	fd;

	if (r->type == REDIR_IN)
	{
		fd = open(r->namefile, O_RDONLY);
		if (fd < 0)
			ft_exit_redirections(1, cmd, pipes);
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (r->type == HEREDOC)
	{
		fd = open(r->namefile, O_RDONLY);
		if (fd < 0)
			ft_exit_redirections(1, cmd, pipes);
		dup2(fd, STDIN_FILENO);
		unlink(r->namefile);
		close(fd);
	}
}

static void	apply_out(t_cmd *cmd, t_redir *r, t_pipes *pipes)
{
	int	fd;

	if (r->type == REDIR_OUT)
	{
		fd = open(r->namefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
		{
			ft_exit_redirections(1, cmd, pipes);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (r->type == APPEND)
	{
		fd = open(r->namefile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
			ft_exit_redirections(1, cmd, pipes);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
}

void	redirections(t_cmd *cmd, t_pipes *pipes)
{
	t_redir	*r;

	r = cmd->redir;
	while (r)
	{
		if (r->type == REDIR_IN || r->type == HEREDOC)
			apply_in(cmd, r, pipes);
		else if (r->type == REDIR_OUT || r->type == APPEND)
			apply_out(cmd, r, pipes);
		r = r->next;
	}
}
