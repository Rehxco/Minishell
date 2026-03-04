/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 19:20:06 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/03 13:09:31 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	env_add_back(t_env **lst, t_env *new)
{
	t_env	*tmp;

	tmp = NULL;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

t_env	*create_env_node(char *env_line)
{
	char	*signe_egal;
	t_env	*new;
	size_t	name_len;
	size_t	value_len;

	new = manage_mem(ALLOC, sizeof(t_env), NULL);
	signe_egal = ft_strchr(env_line, '=');
	name_len = signe_egal - env_line;
	value_len = ft_strlen(signe_egal + 1);
	new->var_name = manage_mem(ALLOC, name_len + 1, NULL);
	ft_strlcpy(new->var_name, env_line, name_len + 1);
	new->value = manage_mem(ALLOC, value_len + 1, NULL);
	ft_strlcpy(new->value, signe_egal + 1, value_len + 1);
	new->next = NULL;
	return (new);
}

void	secure_env(t_shell *shell)
{
	char	cwd[4096];
	char	*line;

	shell->env = NULL;
	if (getcwd(cwd, sizeof(cwd)))
	{
		line = manage_mem(ALLOC, ft_strlen(cwd) + 5, NULL);
		ft_strlcpy(line, "PWD=", 5);
		ft_strlcat(line, cwd, ft_strlen(cwd) + 6);
		env_add_back(&shell->env, create_env_node(line));
	}
	env_add_back(&shell->env, create_env_node("SHLVL=1"));
	env_add_back(&shell->env, create_env_node("_=/usr/bin/env"));
	env_add_back(&shell->env, create_env_node("PATH=/usr/bin/"));
}

void	init_shell_and_env(t_shell *shell, char **envp)
{
	int	i;

	i = 0;
	shell->tokens = NULL;
	shell->env = NULL;
	shell->cmds = NULL;
	shell->exit_status = 0;
	if (!envp || !*envp)
	{
		secure_env(shell);
		return ;
	}
	while (envp[i])
	{
		env_add_back(&shell->env, create_env_node(envp[i]));
		i++;
	}
}
