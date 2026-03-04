/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 11:00:01 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 13:14:12 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef enum e_action
{
	ALLOC,
	FREE,
	FREEALL
}					t_action;

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND
}					t_token_type;

typedef struct s_bslash
{
	char			*new_line;
	char			state;
}					t_bslash;

typedef struct s_pipes
{
	int				prev_pipe[2];
	int				curr_pipe[2];
}					t_pipes;

typedef struct s_token
{
	char			*value;
	char			*b_expand;
	t_token_type	type;
	struct s_token	*next;

}					t_token;

typedef struct s_redir
{
	char			*namefile;
	t_token_type	type;
	struct s_redir	*next;
}					t_redir;

typedef struct s_cmd
{
	char			**args;
	t_redir			*redir;

	struct s_cmd	*next;

}					t_cmd;

typedef struct s_env
{
	char			*var_name;
	char			*value;
	struct s_env	*next;

}					t_env;

typedef struct s_shell
{
	t_env			*env;
	t_cmd			*cmds;
	t_token			*tokens;
	pid_t			pid_list[1024];
	int				pid_count;
	int				saved_stdin;
	int				saved_stdout;
	int				saved_in_hd;
	int				exit_status;

}					t_shell;

#endif