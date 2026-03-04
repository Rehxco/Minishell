/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 18:31:33 by sbrochar          #+#    #+#             */
/*   Updated: 2025/11/27 19:04:53 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	is_valid_n_flag(char *args)
{
	int	j;

	if (args[0] != '-')
		return (0);
	if (!args[1])
		return (0);
	j = 1;
	while (args[j])
	{
		if (args[j] != 'n')
			return (0);
		else
			j++;
	}
	return (1);
}

void	exec_echo(char **args, t_shell *shell)
{
	int	i;
	int	nline;

	i = 1;
	nline = 0;
	while (args[i] && (is_valid_n_flag(args[i]) == 1))
	{
		nline = 1;
		i++;
	}
	while (args[i])
	{
		printf("%s", args[i]);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (!nline)
		printf("\n");
	shell->exit_status = 0;
}
