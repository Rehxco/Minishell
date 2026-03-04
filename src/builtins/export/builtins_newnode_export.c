/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_newnode_export.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 18:55:46 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/15 11:46:02 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_env	*create_new_node_for_export(char *name, char *value)
{
	t_env	*new;

	new = manage_mem(ALLOC, sizeof(t_env), NULL);
	if (!new)
		return (NULL);
	new->var_name = ft_strdup(name);
	if (value)
		new->value = ft_strdup(value);
	else
		new->value = ft_strdup("");
	new->next = NULL;
	return (new);
}

t_env	*copy_env_list(t_env *env)
{
	t_env	*copy;
	t_env	*last;
	t_env	*tmp;
	t_env	*new_node;

	copy = NULL;
	last = NULL;
	tmp = env;
	while (tmp)
	{
		new_node = create_new_node_for_export(tmp->var_name, tmp->value);
		if (!new_node)
		{
			free_env_list(copy);
			return (NULL);
		}
		if (!copy)
			copy = new_node;
		else
			last->next = new_node;
		last = new_node;
		tmp = tmp->next;
	}
	return (copy);
}

void	add_env_node_to_end(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!new)
		return ;
	if (*env == NULL)
		*env = new;
	else
	{
		tmp = *env;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

bool	update_or_add_env(t_env **env, char *name, char *value)
{
	t_env	*tmp;
	int		comp;
	t_env	*new;

	tmp = *env;
	comp = 0;
	while (tmp)
	{
		comp = ft_strcmp(tmp->var_name, name);
		if (comp == 0)
		{
			if (tmp->value != NULL)
				manage_mem(FREE, 0, tmp->value);
			tmp->value = ft_strdup(value);
			return (true);
		}
		tmp = tmp->next;
	}
	new = create_new_node_for_export(name, value);
	add_env_node_to_end(env, new);
	return (false);
}
