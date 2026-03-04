/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 15:31:49 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/15 12:05:07 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	*ft_free(t_list **og_alloced_mem, void *adresse_to_free)
{
	t_list	*next_node;
	t_list	*prev_node;
	t_list	*current_node;

	current_node = *og_alloced_mem;
	prev_node = NULL;
	while (current_node && (current_node->content != adresse_to_free))
	{
		if (current_node->next == NULL)
			return (NULL);
		prev_node = current_node;
		current_node = current_node->next;
	}
	next_node = current_node->next;
	free(adresse_to_free);
	free(current_node);
	if (prev_node)
		prev_node->next = next_node;
	else
		(*og_alloced_mem) = next_node;
	return (NULL);
}

void	*ft_free_all(t_list *alloc_mem)
{
	t_list	*next_node;

	while (alloc_mem)
	{
		free(alloc_mem->content);
		next_node = alloc_mem->next;
		free(alloc_mem);
		alloc_mem = next_node;
	}
	return (NULL);
}

static void	*ft_malloc(t_list **alloced_mem, size_t size)
{
	t_list	*new_node;
	void	*new_adress;

	new_node = malloc(sizeof(t_list));
	if (new_node == NULL)
	{
		printf("Mem alloc of new node failed");
		ft_free_all(*alloced_mem);
		exit(1);
	}
	new_adress = malloc(size);
	if (new_adress == NULL)
	{
		printf("Mem alloc of new adressfailed");
		ft_free_all(*alloced_mem);
		exit(1);
	}
	new_node->content = new_adress;
	new_node->next = NULL;
	ft_lstadd_back(alloced_mem, new_node);
	return (new_adress);
}

void	*manage_mem(t_action action, size_t size, void *adresse_to_free)
{
	static t_list	*alloced_mem = NULL;

	if (action == ALLOC)
		return (ft_malloc(&alloced_mem, size));
	else if (action == FREE)
		return (ft_free(&alloced_mem, adresse_to_free));
	else if (action == FREEALL)
	{
		ft_free_all(alloced_mem);
		alloced_mem = NULL;
		return (NULL);
	}
	else
		printf("Called manage mem with incorect action %u", action);
	return (NULL);
}

void	ft_free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}
