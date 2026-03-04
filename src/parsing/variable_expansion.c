/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable_expansion.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 10:20:15 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 15:28:51 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_env_value_by_span(t_shell *shell, char *s, int start, int len)
{
	t_env	*tmp;

	tmp = shell->env;
	while (tmp)
	{
		if (!tmp->value)
			return (ft_strdup(""));
		if ((int)ft_strlen(tmp->var_name) == len && ft_strncmp(tmp->var_name,
				&s[start], len) == 0)
			return (ft_strdup(tmp->value));
		tmp = tmp->next;
	}
	return (ft_strdup(""));
}

char	*rebuild_string(char *before, char *value, char *after)
{
	char	*new_str;
	size_t	total;

	total = ft_strlen(before) + ft_strlen(value) + ft_strlen(after);
	new_str = manage_mem(ALLOC, total + 1, NULL);
	new_str[0] = '\0';
	ft_strlcpy(new_str, before, total + 1);
	ft_strlcat(new_str, value, total + 1);
	ft_strlcat(new_str, after, total + 1);
	free(before);
	free(after);
	return (new_str);
}

char	*expand_one_var(char *str, int dollar_index, t_shell *shell)
{
	int		end;
	char	*before;
	char	*after;
	char	*value;
	char	*new_str;

	end = dollar_index + 1;
	if (str[end] == '?')
	{
		value = ft_itoa(shell->exit_status);
		end++;
	}
	else
	{
		while (str[end] && (ft_isalnum(str[end]) || str[end] == '_'))
			end++;
		value = get_env_value_by_span(shell, str, dollar_index + 1, end
				- (dollar_index + 1));
	}
	before = ft_substr(str, 0, dollar_index);
	after = ft_substr(str, end, ft_strlen(str) - end);
	new_str = rebuild_string(before, value, after);
	manage_mem(FREE, 0, value);
	return (manage_mem(FREE, 0, str), new_str);
}

char	*expand(char *str, t_shell *shell)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && (i == 0 || str[i - 1] != '\\') && ((str[i
						+ 1] >= 'A' && str[i + 1] <= 'Z') || (str[i + 1] >= 'a'
					&& str[i + 1] <= 'z') || str[i + 1] == '?' || str[i
					+ 1] == '_'))
		{
			str = expand_one_var(str, i, shell);
			i = 0;
			continue ;
		}
		i++;
	}
	return (str);
}
