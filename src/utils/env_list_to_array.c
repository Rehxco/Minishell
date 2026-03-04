/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list_to_array.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 19:18:00 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 16:30:26 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*join_line(t_env *env)
{
	char	*line;
	int		line_len;

	line_len = (ft_strlen(env->value) + ft_strlen(env->var_name) + 2);
	line = manage_mem(ALLOC, line_len, NULL);
	ft_strlcpy(line, env->var_name, line_len);
	ft_strlcat(line, "=", line_len);
	ft_strlcat(line, env->value, line_len);
	return (line);
}

char	**env_list_to_array(t_env *env)
{
	char	**array;
	int		i;
	int		count;
	t_env	*tmp;

	tmp = env;
	i = 0;
	count = 0;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	array = manage_mem(ALLOC, (count + 1) * sizeof(char *), NULL);
	while (env)
	{
		if (!env->value || !env->var_name)
			return (NULL);
		array[i] = join_line(env);
		i++;
		env = env->next;
	}
	array[i] = NULL;
	return (array);
}
