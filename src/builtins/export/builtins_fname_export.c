/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_fname_export.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 21:32:17 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/09 16:28:42 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	split_export_arg(char *arg, char **name, char **value)
{
	int	i;

	*value = NULL;
	i = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	if (arg[i] == '\0')
		*value = NULL;
	*name = ft_substr(arg, 0, i);
	if (arg[i] == '=')
		*value = ft_strdup(arg + i + 1);
}

bool	handle_invalid_name(char *name, char *value)
{
	if (validate_name_export(name) == false)
	{
		printf("export: '%s': not a valid identifier\n", name);
		free(name);
		if (value)
			manage_mem(FREE, 0, value);
		return (true);
	}
	return (false);
}

void	update_env_export(t_env **env, char *name, char *value)
{
	t_env	*tmp;
	int		comp;
	t_env	*new;

	tmp = *env;
	while (tmp)
	{
		comp = ft_strcmp(tmp->var_name, name);
		if (comp == 0)
		{
			if (value != NULL)
			{
				manage_mem(FREE, 0, tmp->value);
				tmp->value = ft_strdup(value);
			}
			return ;
		}
		tmp = tmp->next;
	}
	new = create_new_node_for_export(name, value);
	add_env_node_to_end(env, new);
}

int	process_export_arg(t_shell *shell, char **args)
{
	int		n;
	char	*name;
	char	*value;
	int		modified;

	n = 1;
	modified = 0;
	while (args[n] != NULL)
	{
		split_export_arg(args[n], &name, &value);
		if (handle_invalid_name(name, value))
		{
			n++;
			continue ;
		}
		update_env_export(&shell->env, name, value);
		modified = 1;
		free(name);
		if (value)
			manage_mem(FREE, 0, value);
		n++;
	}
	return (modified);
}
