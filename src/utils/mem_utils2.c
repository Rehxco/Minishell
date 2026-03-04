/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 12:29:55 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/03 10:29:10 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	free_args(char **args)
{
	int	i;

	i = 0;
	while (args[i])
		manage_mem(FREE, 0, args[i++]);
	manage_mem(FREE, 0, args);
}

void	free_cmds(t_cmd *cmds)
{
	t_cmd	*next_cmd;
	t_redir	*red;
	t_redir	*next_red;

	while (cmds)
	{
		next_cmd = cmds->next;
		if (cmds->args)
			free_args(cmds->args);
		red = cmds->redir;
		while (red)
		{
			next_red = red->next;
			if (red->namefile && red->type == HEREDOC)
				unlink(red->namefile);
			if (red->namefile)
				manage_mem(FREE, 0, red->namefile);
			manage_mem(FREE, 0, red);
			red = next_red;
		}
		manage_mem(FREE, 0, cmds);
		cmds = next_cmd;
	}
}

void	free_env_list(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		if (env->var_name)
			manage_mem(FREE, 0, env->var_name);
		if (env->value)
			manage_mem(FREE, 0, env->value);
		manage_mem(FREE, 0, env);
		env = tmp;
	}
}

void	free_tokens(t_token *tok)
{
	t_token	*next;

	while (tok)
	{
		next = tok->next;
		if (tok->value)
			manage_mem(FREE, 0, tok->value);
		manage_mem(FREE, 0, tok);
		tok = next;
	}
}

void	clean_end_loop(t_shell *shell, char *line)
{
	free_cmds(shell->cmds);
	free_tokens(shell->tokens);
	free(line);
}
