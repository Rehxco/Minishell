/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 15:46:55 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 13:57:30 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*remove_quotes_exterieures(char *str)
{
	int		len;
	char	quote;
	char	*res;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	if (len < 2)
		return (ft_strdup(str));
	quote = 0;
	if ((str[0] == '"' || str[0] == '\'') && str[0] == str[len - 1])
		quote = str[0];
	if (quote)
	{
		res = manage_mem(ALLOC, len - 1, NULL);
		ft_strlcpy(res, &str[1], len - 1);
		return (res);
	}
	return (ft_strdup(str));
}

int	detect_quotes(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '"')
			return (1);
		else if (str[i] == '\'')
			return (2);
		i++;
	}
	return (0);
}
