/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wrappers.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 17:24:23 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/02 16:41:34 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_getcwd(char *buf, size_t size)
{
	if (NULL == getcwd(buf, size))
		perror(RED "getcwd failed\n" RST);
}

pid_t	ft_fork(t_shell *shell)
{
	pid_t	pid;

	(void)shell;
	pid = fork();
	if (pid < 0)
	{
		perror(RED "Fork failed\n" RST);
		ft_exit(EXIT_FAILURE);
	}
	return (pid);
}

void	ft_execve(const char *path, char *const argv[], char *const envp[])
{
	struct stat	st;

	if (!path || !argv || !envp)
	{
		perror("Failed execve\n");
		ft_exit(EXIT_FAILURE);
	}
	if (stat(path, &st) == 0)
	{
		if (S_ISDIR(st.st_mode))
		{
			errno = EISDIR;
			ft_putstr_fd("minishell: ", 2);
			perror(path);
			ft_exit(126);
		}
	}
	if (execve(path, argv, envp) == -1)
	{
		perror(path);
		if (errno == ENOENT)
			ft_exit(127);
		else
			ft_exit(126);
	}
}

void	ft_exit(int exitcode)
{
	manage_mem(FREEALL, 0, NULL);
	exit(exitcode);
}
