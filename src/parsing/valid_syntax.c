/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 13:19:05 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 14:05:20 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	valid_pipe_target(t_token *tok)
{
	if (!tok->next)
	{
		put_syntax_error("newline");
		return (1);
	}
	if (tok->next->type == PIPE)
	{
		put_syntax_error("|");
		return (1);
	}
	if (tok->next->type != WORD && tok->next->type != REDIR_IN
		&& tok->next->type != REDIR_OUT && tok->next->type != APPEND
		&& tok->next->type != HEREDOC)
	{
		put_syntax_error(tok->next->value);
		return (1);
	}
	return (0);
}

static int	valid_pipe(t_token *tok)
{
	if (!tok)
		return (0);
	if (tok->type == PIPE)
	{
		if (!tok->next)
			put_syntax_error("|");
		else if (tok->next->type == PIPE)
			put_syntax_error("||");
		else
			put_syntax_error("|");
		return (1);
	}
	while (tok)
	{
		if (tok->type == PIPE)
		{
			if (valid_pipe_target(tok))
				return (1);
		}
		tok = tok->next;
	}
	return (0);
}

static int	is_valid_redir_target(t_token *tok)
{
	if (!tok)
		return (0);
	return (tok->type == WORD);
}

static int	valid_redir(t_token *tok)
{
	while (tok)
	{
		if (tok->type == REDIR_IN || tok->type == REDIR_OUT
			|| tok->type == APPEND || tok->type == HEREDOC)
		{
			if (!tok->next || !is_valid_redir_target(tok->next))
			{
				if (!tok->next)
					put_syntax_error("newline");
				else
					put_syntax_error(tok->next->value);
				return (1);
			}
		}
		tok = tok->next;
	}
	return (0);
}

int	valid_syntax(t_token *tok, t_shell *shell)
{
	if (valid_redir(tok))
	{
		shell->exit_status = 1;
		return (1);
	}
	if (valid_pipe(tok))
	{
		shell->exit_status = 1;
		return (1);
	}
	return (0);
}
