/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc_util.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 13:02:38 by iekmen            #+#    #+#             */
/*   Updated: 2025/10/27 15:51:30 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <stdlib.h>

t_malloc	**ptr_struct(void)
{
	static t_malloc	*ptr = NULL;

	return (&ptr);
}

char	*gc_strdup(const char *s)
{
	size_t	i;
	size_t	length;
	char	*copy;

	i = 0;
	length = ft_strlen(s);
	copy = (char *)ft_malloc((length + 1) * sizeof(char));
	if (!copy)
		return (0);
	while (i < length)
	{
		copy[i] = s[i];
		i++;
	}
	copy[length] = '\0';
	return (copy);
}

char	*gc_strjoin(const char *s1, const char *s2)
{
	int		i;
	int		j;
	char	*str;

	if (!s1 && !s2)
		return (0);
	str = (char *)ft_malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}

void	ft_free(void *ptr)
{
	t_malloc	**list;
	t_malloc	*current;
	t_malloc	*prev;

	if (!ptr)
		return ;
	list = ptr_struct();
	current = *list;
	prev = NULL;
	while (current)
	{
		if (current->ptr == ptr)
		{
			if (prev)
				prev->next = current->next;
			else
				*list = current->next;
			free(current->ptr);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

void	free_list(void)
{
	t_malloc	*tmp;
	t_malloc	**list;

	list = ptr_struct();
	while (*list)
	{
		tmp = *list;
		*list = (*list)->next;
		free(tmp->ptr);
		free(tmp);
	}
}
