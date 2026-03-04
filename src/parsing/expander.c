/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 16:48:04 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/04 19:12:59 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_quoted(char *str, int *i, t_shell *shell)
{
	char	quote;
	int		start;
	char	*sub;

	quote = str[(*i)++];
	start = *i;
	while (str[*i] && str[*i] != quote)
		(*i)++;
	sub = ft_strndup(&str[start], *i - start);
	if (str[*i] == quote)
		(*i)++;
	if (quote == '"')
		return (expand(sub, shell));
	return (sub);
}

static char	*get_text(char *str, int *i, t_shell *shell)
{
	int	start;

	start = *i;
	while (str[*i] && str[*i] != '\'' && str[*i] != '"')
		(*i)++;
	return (expand(ft_strndup(&str[start], *i - start), shell));
}

static char	*append_segment(char *res, char *seg)
{
	char	*new_s;
	size_t	len[2];

	len[0] = 0;
	if (res)
		len[0] = ft_strlen(res);
	len[1] = 0;
	if (seg)
		len[1] = ft_strlen(seg);
	new_s = manage_mem(ALLOC, len[0] + len[1] + 1, NULL);
	if (!new_s)
		return (NULL);
	new_s[0] = '\0';
	if (res)
	{
		ft_strlcpy(new_s, res, len[0] + 1);
		manage_mem(FREE, 0, res);
	}
	if (seg)
	{
		ft_strlcat(new_s, seg, len[0] + len[1] + 1);
		manage_mem(FREE, 0, seg);
	}
	return (new_s);
}

void	expand_token(t_token *token, t_shell *shell)
{
	char	*result;
	int		i;

	result = NULL;
	i = 0;
	while (token->value[i])
	{
		if (token->value[i] == '\'' || token->value[i] == '"')
			result = append_segment(result, get_quoted(token->value, &i,
						shell));
		else
			result = append_segment(result, get_text(token->value, &i, shell));
	}
	manage_mem(FREE, 0, token->value);
	token->value = result;
}

void	expander(t_token *tok, t_shell *shell)
{
	t_token	*cur;

	cur = tok;
	while (cur)
	{
		expand_token(cur, shell);
		cur = cur->next;
	}
}
