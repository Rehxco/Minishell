/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_cd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 21:36:41 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/09 13:02:43 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*find_cd_path(char **args, t_shell *shell)
{
	char	*path;

	if (!args[1])
	{
		path = get_env_value("HOME", shell->env);
		if (!path)
		{
			write(2, "minishell: cd: HOME not set\n", 29);
			shell->exit_status = 1;
			return (NULL);
		}
		return (path);
	}
	else if (ft_strcmp(args[1], "-") == 0)
	{
		path = get_env_value("OLDPWD", shell->env);
		if (!path)
		{
			write(2, "minishell: cd: OLDPWD not set\n", 31);
			shell->exit_status = 1;
			return (NULL);
		}
		return (printf("%s\n", path), path);
	}
	return (args[1]);
}

void	update_wd_env(t_shell *shell, char *old_path)
{
	char	*new_path;

	if (old_path)
	{
		update_env_export(&shell->env, "OLDPWD", old_path);
		free(old_path);
	}
	new_path = getcwd(NULL, 0);
	if (new_path)
	{
		update_env_export(&shell->env, "PWD", new_path);
		free(new_path);
	}
}

static void	error_cd(t_shell *shell)
{
	write(2, "minishell: cd: too many arguments\n", 35);
	shell->exit_status = 1;
}

void	exec_cd(char **args, t_shell *shell, t_cmd *cmd)
{
	int		i;
	char	*old_path;
	char	*path;

	if (cmd->args[1] != NULL && cmd->args[2])
		return (error_cd(shell));
	old_path = getcwd(NULL, 0);
	path = find_cd_path(args, shell);
	if (path == NULL)
	{
		free(old_path);
		return ;
	}
	i = chdir(path);
	if (i == -1)
	{
		write(2, "minishell: cd: ", 15);
		perror(path);
		shell->exit_status = 1;
		free(old_path);
		return ;
	}
	update_wd_env(shell, old_path);
}
