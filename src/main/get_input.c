/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_input.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 19:54:20 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 15:28:23 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_input(void)
{
	char	*input;
	char	cwd[1024];
	char	*prompt;

	input = NULL;
	ft_getcwd(cwd, sizeof(cwd));
	prompt = ft_strjoin(cwd, "-> ");
	input = readline(prompt);
	manage_mem(FREE, 0, prompt);
	if (input == NULL)
	{
		printf("[EOF]\n");
		return (NULL);
	}
	if (*input == '\0')
	{
		free(input);
		return (get_input());
	}
	add_history(input);
	return (input);
}
