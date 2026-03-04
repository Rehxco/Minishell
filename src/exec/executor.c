/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:42:33 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/04 11:36:44 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	close_stdin_and_stdout(t_shell *shell)
{
	close(shell->saved_stdin);
	close(shell->saved_stdout);
}

void	handle_child_exit_status(t_shell *shell, int status)
{
	if (WIFEXITED(status))
		shell->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			write(1, "\n", 1);
			shell->exit_status = 130;
		}
		else if (WTERMSIG(status) == SIGQUIT)
		{
			write(1, "Quit (core dumped)\n", 19);
			shell->exit_status = 131;
		}
	}
}

void	exec_cmd(t_shell *shell, t_cmd *cmd)
{
	char	*path;

	if (!cmd || !cmd->args || !cmd->args[0])
		ft_exit(0);
	set_sigint_default_child();
	path = find_cmd_path(cmd->args[0], shell->env);
	if (!path)
	{
		if (!ft_strchr(cmd->args[0], '/'))
		{
			write(2, "minishell: ", 11);
			write(2, cmd->args[0], ft_strlen(cmd->args[0]));
			write(2, ": command not found\n", 21);
		}
		ft_exit(127);
	}
	ft_execve(path, cmd->args, env_list_to_array(shell->env));
	manage_mem(FREE, 0, path);
	perror("execve");
	exit(1);
}

void	exec_single_external_cmd(t_shell *shell, t_cmd *cmd)
{
	pid_t	pid;
	int		status;

	close_stdin_and_stdout(shell);
	ignore_sigint();
	pid = fork();
	if (pid == 0)
	{
		redirections(shell->cmds, NULL);
		set_sigint_default_child();
		exec_cmd(shell, cmd);
	}
	waitpid(pid, &status, 0);
	handle_child_exit_status(shell, status);
	set_sigint_handler_parent();
}

void	executor(t_shell *shell)
{
	shell->saved_stdin = dup(STDIN_FILENO);
	shell->saved_stdout = dup(STDOUT_FILENO);
	if (!shell->cmds)
		return ;
	if (!shell->cmds->next)
	{
		if (is_builtin(shell->cmds->args[0]))
		{
			if (builtins_redirections(shell->cmds, shell))
				return ;
			exec_builtins(shell, shell->cmds);
			dup2(shell->saved_stdin, STDIN_FILENO);
			dup2(shell->saved_stdout, STDOUT_FILENO);
			close_stdin_and_stdout(shell);
		}
		else
			exec_single_external_cmd(shell, shell->cmds);
		close_stdin_and_stdout(shell);
	}
	else
		exec_pipeline(shell);
}
