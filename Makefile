# ==============================
#        MINISHELL MAKEFILE
# ==============================

NAME		= minishell

# ---- Dossiers ----
SRC_DIR		= src
INC_DIR		= includes
LIBFT_DIR	= $(INC_DIR)/LIBFT
OBJ_DIR		= obj

# ---- Fichiers sources ----
SRCS		= 	src/builtins/export/builtins_fname_export.c \
				src/builtins/export/builtins_newnode_export.c \
				src/builtins/export/builtins_swap_export.c \
				src/builtins/builtin_echo.c \
				src/builtins/builtins_cd.c \
				src/builtins/builtins_unset.c \
				src/builtins/exec_builtins.c \
				src/exec/redirections/builtins_redirections.c \
				src/exec/redirections/pipe_redirection.c \
				src/exec/redirections/redirections.c \
				src/exec/exec_pipe_line.c \
				src/exec/executor.c \
				src/exec/find_cmd_path.c \
				src/main/get_input.c \
				src/main/main.c \
				src/utils/append_token.c \
				src/utils/env_list_to_array.c \
				src/utils/handle_backslash.c \
				src/utils/mem_utils2.c \
				src/utils/mem_utils.c \
				src/utils/str_utils.c \
				src/utils/utils_compare2.c \
				src/utils/utils_compare.c \
				src/utils/utils_quotes.c \
				src/utils/unclosed_quotes.c \
				src/utils/wrappers.c \
				src/utils/pipe_utils.c \
				src/parsing/build_cmds_list.c \
				src/parsing/create_heredoc.c \
				src/parsing/expander.c \
				src/parsing/fill_args.c \
				src/parsing/fill_redir.c \
				src/parsing/init_shell.c \
				src/parsing/tokenize_line.c \
				src/parsing/valid_syntax.c \
				src/parsing/variable_expansion.c \
				src/signals/init_signals.c \
				src/signals/touch_control.c

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# ---- Compilation ----
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g\
			  -I$(INC_DIR) \
			  -I$(LIBFT_DIR)/includes
LDFLAGS		= -L$(LIBFT_DIR) -lft -lreadline

# ---- Couleurs ----
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
RED			= \033[0;31m
RESET		= \033[0m

# ---- Règles ----
all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(OBJS) $(LDFLAGS) -o $@
	@echo "$(GREEN)[OK]$(RESET) Compilation terminée : $(YELLOW)$(NAME)$(RESET)"

# Compilation des .c en .o (avec création des dossiers nécessaires)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/minishell.h
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)[CC]$(RESET) $<"

# Nettoyage
clean:
	@rm -rf $(OBJ_DIR)
	@echo "$(RED)[CLEAN]$(RESET) fichiers objets supprimés"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)[FCLEAN]$(RESET) binaire supprimé"

re: fclean all

.PHONY: all clean fclean re
