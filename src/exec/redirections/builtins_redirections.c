/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_redirections.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 12:43:40 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 13:12:07 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static void	ft_exit_redirections_builtins(t_cmd *cmd, t_shell *shell)
{
	close(shell->saved_stdin);
	close(shell->saved_stdout);
	write(2, "minishell: ", 12);
	perror(cmd->redir->namefile);
	return ;
}

static void	apply_in(t_cmd *cmd, t_redir *r)
{
	int	fd;

	if (r->type == REDIR_IN)
	{
		fd = open(r->namefile, O_RDONLY);
		if (fd < 0)
			ft_exit_redirections_builtins(cmd, NULL);
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (r->type == HEREDOC)
	{
		fd = open(r->namefile, O_RDONLY);
		if (fd < 0)
			exit(1);
		dup2(fd, STDIN_FILENO);
		unlink(r->namefile);
		close(fd);
	}
}

static int	apply_out(t_cmd *cmd, t_redir *r, t_shell *shell)
{
	int	fd;

	if (r->type == REDIR_OUT)
	{
		fd = open(r->namefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
		{
			ft_exit_redirections_builtins(cmd, shell);
			return (1);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (r->type == APPEND)
	{
		fd = open(r->namefile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
			ft_exit_redirections_builtins(cmd, shell);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (0);
}

int	builtins_redirections(t_cmd *cmd, t_shell *shell)
{
	t_redir	*r;

	r = cmd->redir;
	while (r)
	{
		if (r->type == REDIR_IN || r->type == HEREDOC)
			apply_in(cmd, r);
		else if (r->type == REDIR_OUT || r->type == APPEND)
			if (apply_out(cmd, r, shell))
				return (1);
		r = r->next;
	}
	return (0);
}
