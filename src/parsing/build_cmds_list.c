/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_cmds_list.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 13:03:18 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 13:01:12 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = manage_mem(ALLOC, sizeof(t_cmd), NULL);
	cmd->args = NULL;
	cmd->redir = NULL;
	cmd->next = NULL;
	return (cmd);
}

static void	add_cmd_back(t_cmd **head, t_cmd *new)
{
	t_cmd	*tmp;

	if (!*head)
		*head = new;
	else
	{
		tmp = *head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

t_cmd	*build_cmds_list(t_shell *shell)
{
	t_cmd	*head;
	t_cmd	*new;
	t_token	*tok;

	tok = shell->tokens;
	head = NULL;
	while (tok)
	{
		new = new_cmd();
		if (!new)
			return (NULL);
		new->args = fill_args(tok);
		if (fill_redir(new, tok, shell))
		{
			free_cmds(head);
			return (NULL);
		}
		add_cmd_back(&head, new);
		while (tok && tok->type != PIPE)
			tok = tok->next;
		if (tok && tok->type == PIPE)
			tok = tok->next;
	}
	return (head);
}
