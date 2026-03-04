/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:18:29 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/11/28 18:17:03 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*get_env_value(const char *name, t_env *env)
{
	while (env)
	{
		if (!ft_strcmp(env->var_name, name))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

char	*join_path(const char *dir, const char *cmd)
{
	char	*tmp;
	char	*full_path;

	if (!dir || !cmd)
		return (NULL);
	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full_path = ft_strjoin(tmp, cmd);
	manage_mem(FREE, 0, tmp);
	return (full_path);
}

int	access_ok(const char *cmd)
{
	if (access(cmd, F_OK) != 0)
	{
		write(2, "minishell: ", 11);
		write(2, cmd, ft_strlen(cmd));
		write(2, ": No such file or directory\n", 28);
		return (0);
	}
	if (access(cmd, X_OK) != 0)
	{
		write(2, "minishell: ", 11);
		write(2, cmd, ft_strlen(cmd));
		write(2, ": No such file or directory", 27);
		return (0);
	}
	return (1);
}

char	*test_paths(char **paths, const char *cmd)
{
	int		i;
	char	*full_paths;

	i = 0;
	while (paths[i])
	{
		full_paths = join_path(paths[i], cmd);
		if (!full_paths)
		{
			ft_free_split(paths);
			return (NULL);
		}
		if (access(full_paths, X_OK) == 0)
		{
			ft_free_split(paths);
			return (full_paths);
		}
		manage_mem(FREE, 0, full_paths);
		i++;
	}
	ft_free_split(paths);
	return (NULL);
}

char	*find_cmd_path(const char *cmd, t_env *env)
{
	char	*path_env;
	char	**paths;

	if (ft_strchr(cmd, '/'))
	{
		if (!access_ok(cmd))
			return (NULL);
		return (ft_strdup(cmd));
	}
	path_env = get_env_value("PATH", env);
	if (!path_env || !*path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	return (test_paths(paths, cmd));
}
