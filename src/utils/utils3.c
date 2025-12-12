/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 12:38:27 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/12 14:05:51 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	set_floor_v2(char *line, int *flag, int i)
{
	if (i != 3)
	{
		*flag = 1;
		return (1);
	}
	line = skip_spaces(line);
	if (*line != '\0' && *line != '\n')
	{
		*flag = 1;
		return (1);
	}
	return (0);
}

int	set_ceiling_v2(char *line, int *flag, int i)
{
	if (i != 3)
	{
		*flag = 1;
		return (1);
	}
	line = skip_spaces(line);
	if (*line != '\0' && *line != '\n')
	{
		*flag = 1;
		return (1);
	}
	return (0);
}
