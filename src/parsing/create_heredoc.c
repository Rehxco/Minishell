/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 12:35:37 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 11:36:17 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	hdoc_cleanup(int saved_in_hd, char *tmpfile, int fd)
{
	dup2(saved_in_hd, STDIN_FILENO);
	close(saved_in_hd);
	close(fd);
	unlink(tmpfile);
	set_sigint_handler_parent();
	manage_mem(FREE, 0, tmpfile);
	return (1);
}

static int	readline_loop(t_shell *shell, char *delimiter, char *tmpfile,
		int fd)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (g_signal_code_error == 130)
			return (hdoc_cleanup(shell->saved_in_hd, tmpfile, fd));
		if (!line || ft_strcmp(line, delimiter) == 0)
		{
			if (line)
				free(line);
			return (0);
		}
		line = expand(line, shell);
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		manage_mem(FREE, 0, line);
	}
	return (0);
}

char	*create_heredoc(char *delimiter, t_shell *shell)
{
	int			fd;
	static int	file_id;
	char		*id;
	char		*tmpfile;

	shell->saved_in_hd = dup(STDIN_FILENO);
	id = ft_itoa(file_id++);
	tmpfile = ft_strjoin("/tmp/minishell_hdoc_", id);
	manage_mem(FREE, 0, id);
	fd = open(tmpfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		free(tmpfile);
		close(shell->saved_in_hd);
		return (NULL);
	}
	signal(SIGINT, sigint_handler_heredoc);
	if (readline_loop(shell, delimiter, tmpfile, fd))
		return (NULL);
	dup2(shell->saved_in_hd, STDIN_FILENO);
	close(shell->saved_in_hd);
	set_sigint_handler_parent();
	close(fd);
	return (tmpfile);
}
