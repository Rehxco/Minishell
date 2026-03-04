/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 15:47:43 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 14:35:00 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*take_operator(char *line, int *i)
{
	char	*operator;
	int		len;

	len = 1;
	if ((line[*i] == '>' && line[*i + 1] == '>') || (line[*i] == '<' && line[*i
				+ 1] == '<'))
		len = 2;
	operator = manage_mem(ALLOC, len + 1, NULL);
	ft_strlcpy(operator, & line[*i], len + 1);
	(*i) += len;
	return (operator);
}

char	*take_arg(char *line, int *i)
{
	int		quotes;
	int		j;
	char	*word;

	quotes = 0;
	j = 0;
	word = manage_mem(ALLOC, ft_strlen(line) + 1, NULL);
	while (line[*i])
	{
		if (!quotes && (ft_isspace(line[*i]) || is_operator(line[*i])))
			break ;
		if (line[*i] == '\'' || line[*i] == '"')
		{
			if (!quotes)
				quotes = line[*i];
			else if (quotes == line[*i])
				quotes = 0;
			word[j++] = line[(*i)++];
			continue ;
		}
		word[j++] = line[(*i)++];
	}
	word[j] = '\0';
	return (word);
}

char	*extract_token(char *line, int *i)
{
	char	*tok;

	if (is_operator(line[*i]))
		tok = take_operator(line, i);
	else
		tok = take_arg(line, i);
	if (!tok)
		return (NULL);
	return (tok);
}

t_token	*new_token(char *value)
{
	t_token	*tok;

	tok = manage_mem(ALLOC, sizeof(t_token), NULL);
	tok->type = get_type(value);
	tok->value = value;
	tok->b_expand = ft_strdup(remove_quotes_exterieures(value));
	tok->next = NULL;
	return (tok);
}

t_token	*tokenize_line(char *input, t_shell *shell)
{
	char	*line;
	int		i;
	t_token	*head;
	t_token	*tail;
	t_token	*new;

	head = NULL;
	tail = NULL;
	i = 0;
	line = handle_backslash(input);
	if (has_unclosed_quotes(input))
		return (put_quotes_error(shell), NULL);
	while (line && line[i])
	{
		while (ft_isspace(line[i]) && line[i])
			i++;
		if (!line[i])
			break ;
		new = new_token(extract_token(line, &i));
		append_token(&head, &tail, new);
	}
	manage_mem(FREE, 0, line);
	if (valid_syntax(head, shell))
		return (NULL);
	return (head);
}
