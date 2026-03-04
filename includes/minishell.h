/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 17:10:24 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/11 14:35:47 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "LIBFT/includes/libft.h"
# include "color.h"
# include "struct.h"
# include <curses.h>
# include <errno.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <term.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_signal_code_error;

//======== WRAPPERS ===========

char							*ft_strdup(const char *src);

char							*ft_strjoin(const char *s1, const char *s2);

void							ft_getcwd(char *buf, size_t size);

void							ft_execve(const char *path, char *const argv[],
									char *const envp[]);

pid_t							ft_fork(t_shell *shell);

void							*manage_mem(t_action action, size_t size,
									void *adresse_to_free);

void							ft_exit(int exitcode);

//========== UTILS ================

char							*ft_strndup(const char *s, size_t n);

void							free_cmds(t_cmd *cmds);

void							ft_free_split(char **split);

void							free_tokens(t_token *tok);

char							*remove_quotes_exterieures(char *str);

int								detect_quotes(char *str);

void							put_quotes_error(t_shell *shell);

int								has_unclosed_quotes(const char *s);

int								ft_strcmp(const char *s1, const char *s2);

t_token_type					get_type(char *token);

int								is_operator(char c);

int								ft_isspace(char c);

char							*get_input(void);

char							*get_env_value(const char *name, t_env *env);

int								is_builtin(char *cmd);

void							clean_end_loop(t_shell *shell, char *line);

void							append_token(t_token **head, t_token **tail,
									t_token *new);

int								ft_isnumeric_exit(char *str, long long *result);

void							close_pipe(int pipefd[2]);

void							close_reset(int *fd);

//======== PARSING =============

void							init_shell_and_env(t_shell *shell, char **envp);

char							*handle_backslash(char *line);

t_token							*tokenize_line(char *line, t_shell *shell);

void							expander(t_token *tok, t_shell *shell);

char							*expand(char *str, t_shell *shell);

t_cmd							*build_cmds_list(t_shell *shell);

char							**fill_args(t_token *tok);

int								fill_redir(t_cmd *cmd, t_token *tok,
									t_shell *shell);

char							*create_heredoc(char *delimiter,
									t_shell *shell);

int								valid_syntax(t_token *tok, t_shell *shell);

void							put_syntax_error(char *value);

//======== EXEC PART ===========

void							executor(t_shell *shell);

void							exec_cmd(t_shell *shell, t_cmd *cmd);

char							*find_cmd_path(const char *cmd, t_env *env);

char							**env_list_to_array(t_env *env);

void							redirections(t_cmd *cmd, t_pipes *pipes);

int								builtins_redirections(t_cmd *cmd,
									t_shell *shell);

void							handle_child_exit_status(t_shell *shell,
									int status);

void							exec_pipeline(t_shell *shell);

void							setup_and_fork(t_shell *shell, t_cmd *cmd,
									t_pipes *pipes);

void							exec_child(t_shell *shell, t_cmd *cmd,
									t_pipes *pipes);

void							exec_parent(t_shell *shell, t_cmd *cmd,
									t_pipes *pipes, pid_t pid);

//======== BUILTINS ============

void							exec_builtins(t_shell *shell, t_cmd *cmd);

void							exec_echo(char **args, t_shell *shell);

void							exec_cd(char **args, t_shell *shell,
									t_cmd *cmd);

void							exec_pwd(t_shell *shell, t_cmd *cmd);

void							exec_env(t_shell *shell, t_cmd *cmd);

void							swap_for_export(t_env *tmp);

void							sorting_export(t_env *env);

void							print_sorting_export(t_env *env);

int								process_export_arg(t_shell *shell, char **args);

void							split_export_arg(char *arg, char **name,
									char **value);

void							add_env_node_to_end(t_env **env, t_env *new);

t_env							*create_new_node_for_export(char *name,
									char *value);

void							update_env_export(t_env **env, char *name,
									char *value);

bool							validate_name_export(char *name);

bool							handle_invalid_name(char *name, char *value);

bool							validate_name_unset(char *name);

void							remove_env_var(t_env **env, char *name);

void							exec_unset(t_shell *shell);

void							exec_export(t_shell *shell);

t_env							*copy_env_list(t_env *env);

void							free_env_list(t_env *env);

//=========== SIGNALS ==========

void							sigint_handler(int sig);

void							set_sigint_default_child(void);

void							signal_exit_status(t_shell *shell);

void							init_signals(void);

void							ignore_sigint(void);

void							set_sigint_handler_parent(void);

void							sigint_handler_heredoc(int sig);

#endif