/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 13:02:50 by iekmen            #+#    #+#             */
/*   Updated: 2025/10/27 15:51:03 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

static int	list_has(t_malloc *head, void *ptr)
{
	while (head)
	{
		if (head->ptr == ptr)
			return (1);
		head = head->next;
	}
	return (0);
}

static t_malloc	*new_node(void *ptr)
{
	t_malloc	*new;

	new = (t_malloc *)ft_calloc(1, sizeof(t_malloc));
	if (!new)
		return (NULL);
	new->ptr = ptr;
	new->next = NULL;
	return (new);
}

static void	append_node(t_malloc **head, t_malloc *new)
{
	t_malloc	*cur;

	if (!new)
		return ;
	if (!*head)
	{
		*head = new;
		return ;
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = new;
}

int	gc_add_list(void *ptr)
{
	t_malloc	**list;
	t_malloc	*node;

	if (!ptr)
		return (1);
	list = ptr_struct();
	if (list_has(*list, ptr))
		return (0);
	node = new_node(ptr);
	if (!node)
	{
		free(ptr);
		return (1);
	}
	append_node(list, node);
	return (0);
}

void	*ft_malloc(size_t size)
{
	void	*ptr;

	ptr = ft_calloc(size, 1);
	if (gc_add_list(ptr))
	{
		ft_putstr_fd("Error: Memory allocation failed\n", 2);
		free_list();
		exit(1);
	}
	return (ptr);
}
