/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:43:51 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 14:28:56 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

volatile sig_atomic_t	g_signal_code_error;

int	parsing(t_shell *shell, char *line)
{
	t_token	*tokens;
	t_cmd	*cmds;

	tokens = tokenize_line(line, shell);
	if (!tokens)
		return (1);
	shell->tokens = tokens;
	expander(shell->tokens, shell);
	cmds = build_cmds_list(shell);
	if (!cmds)
	{
		shell->exit_status = 130;
		free_tokens(shell->tokens);
		shell->tokens = NULL;
		return (1);
	}
	shell->cmds = cmds;
	return (0);
}

int	main(int ac, char **av, char **envp)
{
	t_shell	shell;
	char	*line;

	(void)ac;
	(void)av;
	line = NULL;
	init_shell_and_env(&shell, envp);
	init_signals();
	while (true)
	{
		line = get_input();
		signal_exit_status(&shell);
		if (line == NULL)
			break ;
		if (parsing(&shell, line))
		{
			free(line);
			continue ;
		}
		executor(&shell);
		clean_end_loop(&shell, line);
	}
	rl_clear_history();
	manage_mem(FREEALL, 0, NULL);
	return (0);
}
