/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 17:52:25 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/03 10:46:26 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

bool	validate_name_unset(char *name)
{
	int	i;

	i = 0;
	if (!name || !name[0])
		return (false);
	if (name[0] >= '0' && name[0] <= '9')
		return (false);
	while (name[i])
	{
		if (name[i] == '=')
			return (false);
		else if (!((name[i] >= '0' && name[i] <= '9') || (name[i] >= 'a'
					&& name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')
				|| name[i] == '_'))
			return (false);
		i++;
	}
	return (true);
}

void	remove_env_var(t_env **env, char *name)
{
	t_env	*prev;
	t_env	*current;
	int		comp;

	prev = NULL;
	if (!env || !*env)
		return ;
	current = *env;
	while (current)
	{
		comp = ft_strcmp(current->var_name, name);
		if (comp == 0)
		{
			if (prev == NULL)
				*env = current->next;
			else
				prev->next = current->next;
			manage_mem(FREE, 0, current->var_name);
			manage_mem(FREE, 0, current->value);
			manage_mem(FREE, 0, current);
			break ;
		}
		prev = current;
		current = current->next;
	}
}

void	exec_unset(t_shell *shell)
{
	int	i;

	if (shell->cmds->args[1] == NULL)
		return ;
	else
	{
		i = 1;
		while (shell->cmds->args[i])
		{
			if (!validate_name_unset(shell->cmds->args[i]))
				i++;
			else
			{
				remove_env_var(&shell->env, shell->cmds->args[i]);
				i++;
			}
		}
	}
}
