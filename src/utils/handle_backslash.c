/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_backslash.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:48:23 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/03 15:56:31 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	process_backslash_general(char *line, int *i)
{
	(*i)++;
	return (line[*i]);
}

static char	process_backslash_dquote(char *line, int *i)
{
	char	next;

	next = line[*i + 1];
	if (next == '\\' || next == '"' || next == '$')
	{
		(*i)++;
		return (next);
	}
	return (line[*i]);
}

static void	handle_state(t_bslash *bs, char *line, int *i, int *j)
{
	char	c;

	c = line[*i];
	if (bs->state == 0)
	{
		if (c == '\\' && line[*i + 1])
			bs->new_line[(*j)++] = process_backslash_general(line, i);
		else
			bs->new_line[(*j)++] = c;
	}
	else if (bs->state == 1)
	{
		bs->new_line[(*j)++] = c;
	}
	else if (bs->state == 2)
	{
		if (c == '\\')
			bs->new_line[(*j)++] = process_backslash_dquote(line, i);
		else
			bs->new_line[(*j)++] = c;
	}
}

char	*handle_backslash(char *line)
{
	t_bslash	bs;
	int			i;
	int			j;

	i = 0;
	j = 0;
	bs.state = 0;
	bs.new_line = manage_mem(ALLOC, ft_strlen(line) + 1, NULL);
	while (line[i])
	{
		if (bs.state == 0 && line[i] == '\'')
			bs.state = 1;
		else if (bs.state == 0 && line[i] == '"')
			bs.state = 2;
		else if (bs.state == 1 && line[i] == '\'')
			bs.state = 0;
		else if (bs.state == 2 && line[i] == '"')
			bs.state = 0;
		handle_state(&bs, line, &i, &j);
		i++;
	}
	bs.new_line[j] = '\0';
	return (bs.new_line);
}
