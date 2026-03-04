/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 10:27:01 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/11/25 18:20:24 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	count_args(t_token *tok)
{
	int	count;

	count = 0;
	while (tok && tok->type != PIPE)
	{
		if (tok->type == WORD)
			count++;
		if (tok->type == REDIR_IN || tok->type == REDIR_OUT
			|| tok->type == APPEND || tok->type == HEREDOC)
			tok = tok->next;
		tok = tok->next;
	}
	return (count);
}

char	**fill_args(t_token *tok)
{
	int		count;
	char	**args;
	int		i;

	i = 0;
	count = count_args(tok);
	args = manage_mem(ALLOC, sizeof(char *) * (count + 1), NULL);
	while (tok && tok->type != PIPE)
	{
		if (tok->type == WORD)
			args[i++] = ft_strdup(tok->value);
		if (tok->type == REDIR_IN || tok->type == REDIR_OUT
			|| tok->type == APPEND || tok->type == HEREDOC)
			tok = tok->next;
		tok = tok->next;
	}
	args[i] = NULL;
	return (args);
}
