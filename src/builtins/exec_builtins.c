/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 15:04:44 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/15 11:44:53 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	exec_pwd(t_shell *shell, t_cmd *cmd)
{
	char	*cwd;

	if (cmd->args[1])
	{
		ft_putstr_fd("minishell: pwd: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": invalid option\n", 2);
		shell->exit_status = 2;
		return ;
	}
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		perror("getcwd failed");
		return ;
	}
	printf("%s\n", cwd);
	free(cwd);
	shell->exit_status = 0;
}

void	exec_env(t_shell *shell, t_cmd *cmd)
{
	t_env	*tmp;

	if (cmd->args[1])
	{
		write(2, "minishell: env: too many arguments\n", 36);
		shell->exit_status = 1;
		return ;
	}
	tmp = shell->env;
	while (tmp)
	{
		if (tmp->value)
		{
			printf("%s", tmp->var_name);
			printf("=");
			printf("%s\n", tmp->value);
		}
		tmp = tmp->next;
	}
	shell->exit_status = 0;
}

void	exec_export(t_shell *shell)
{
	t_env	*sorted_env;
	int		modified;

	if (shell->cmds->args && shell->cmds->args[1] == NULL)
	{
		sorted_env = copy_env_list(shell->env);
		if (!sorted_env)
			return ;
		sorting_export(sorted_env);
		print_sorting_export(sorted_env);
		free_env_list(sorted_env);
		return ;
	}
	modified = process_export_arg(shell, shell->cmds->args);
}

void	exec_exit(t_shell *shell)
{	
	long long	res;

	res = shell->exit_status;
	ft_putstr_fd("exit\n", 2);
	if (shell->cmds->args[1] && !ft_isnumeric_exit(shell->cmds->args[1], &res))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(shell->cmds->args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		close(shell->saved_stdin);
		close(shell->saved_stdout);
		ft_exit(2);
	}
	else if (shell->cmds->args[1] && shell->cmds->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		shell->exit_status = 1;
		return ;
	}
	close(shell->saved_stdin);
	close(shell->saved_stdout);
	ft_exit((unsigned char)res);
}

void	exec_builtins(t_shell *shell, t_cmd *cmd)
{
	char	**args;	

	args = cmd->args;
	if (!args || !args[0])
		return ;
	if (!ft_strcmp(args[0], "echo"))
		exec_echo(args, shell);
	else if (!ft_strcmp(args[0], "cd"))
		exec_cd(args, shell, cmd);
	else if (!ft_strcmp(args[0], "pwd"))
		exec_pwd(shell, cmd);
	else if (!ft_strcmp(args[0], "env"))
		exec_env(shell, cmd);
	else if (!ft_strcmp(args[0], "export"))
		exec_export(shell);
	else if (!ft_strcmp(args[0], "unset"))
		exec_unset(shell);
	else if (!ft_strcmp(args[0], "exit"))
		exec_exit(shell);
}
