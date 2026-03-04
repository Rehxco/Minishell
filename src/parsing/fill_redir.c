/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_redir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 10:27:07 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 13:00:42 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	add_redir(t_redir **lst, t_token_type type, char *value)
{
	t_redir	*new;
	t_redir	*tmp;

	new = manage_mem(ALLOC, sizeof(t_redir), NULL);
	new->type = type;
	new->namefile = NULL;
	new->next = NULL;
	if (value)
		new->namefile = ft_strdup(value);
	if (!*lst)
		*lst = new;
	else
	{
		tmp = *lst;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

int	fill_redir(t_cmd *cmd, t_token *tok, t_shell *shell)
{
	char	*tmp;

	while (tok && tok->type != PIPE)
	{
		if (tok->next)
		{
			if (tok->type == REDIR_IN)
				add_redir(&cmd->redir, REDIR_IN, tok->next->value);
			else if (tok->type == REDIR_OUT)
				add_redir(&cmd->redir, REDIR_OUT, tok->next->value);
			else if (tok->type == APPEND)
				add_redir(&cmd->redir, APPEND, tok->next->value);
			else if (tok->type == HEREDOC)
			{
				tmp = create_heredoc(tok->next->b_expand, shell);
				if (!tmp)
					return (1);
				add_redir(&cmd->redir, HEREDOC, tmp);
				manage_mem(FREE, 0, tmp);
			}
		}
		tok = tok->next;
	}
	return (0);
}
