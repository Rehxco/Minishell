/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_swap_export.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 19:41:16 by sbrochar          #+#    #+#             */
/*   Updated: 2025/12/15 11:53:19 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

bool	validate_name_export(char *name)
{
	int	i;

	i = 0;
	if (!name || !name[0])
		return (false);
	if (name[0] >= '0' && name[0] <= '9')
		return (false);
	while (name[i])
	{
		if (!((name[i] >= '0' && name[i] <= '9') || (name[i] >= 'a'
					&& name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')
				|| name[i] == '_'))
			return (false);
		i++;
	}
	return (true);
}

void	print_sorting_export(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		printf("%s", tmp->var_name);
		if (!ft_strcmp(tmp->value, ""))
			printf("\n");
		else if (tmp->value)
		{
			printf("=\"%s\"", tmp->value);
			printf("\n");
		}
		tmp = tmp->next;
	}
}

void	swap_for_export(t_env *tmp)
{
	char	*tri;
	char	*tmp_value;

	tri = tmp->var_name;
	tmp->var_name = tmp->next->var_name;
	tmp->next->var_name = tri;
	tmp_value = tmp->value;
	tmp->value = tmp->next->value;
	tmp->next->value = tmp_value;
}

void	sorting_export(t_env *env)
{
	t_env	*tmp;
	int		comp;
	bool	echange;

	echange = true;
	while (echange == true)
	{
		echange = false;
		tmp = env;
		while (tmp->next)
		{
			comp = ft_strcmp(tmp->var_name, tmp->next->var_name);
			if (comp > 0)
			{
				swap_for_export(tmp);
				echange = true;
			}
			tmp = tmp->next;
		}
	}
}
