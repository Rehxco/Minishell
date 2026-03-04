/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unclosed_quotes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 13:40:11 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 14:35:20 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	has_unclosed_quotes(const char *s)
{
	char	open;

	open = 0;
	while (*s)
	{
		if (*s == '\'' || *s == '"')
		{
			if (open == 0)
				open = *s;
			else if (open == *s)
				open = 0;
		}
		s++;
	}
	return (open != 0);
}

void	put_quotes_error(t_shell *shell)
{
	shell->exit_status = 1;
	ft_putstr_fd("minishell: syntax error: input has unclosed quotes\n", 2);
}
