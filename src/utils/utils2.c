/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 12:38:27 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/12 14:04:14 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	create_rgb(int r, int g, int b)
{
	return ((r << 16) | (g << 8) | b);
}

int	read_rgb_value(int *out, char **line, t_data *data, int *flag)
{
	*line = skip_spaces(*line);
	if (**line < '0' || **line > '9')
		return (1);
	*out = fc_atoi(*line, data, flag);
	if ((*out) < 0 || (*out) > 255)
		return (1);
	while (**line && **line != ',')
		(*line)++;
	return (0);
}

int	invalid_after_command(char **line)
{
	if (**line == ',')
	{
		(*line)++;
		if (**line == ',' || **line == '\n' || **line == '\0')
			return (1);
	}
	return (0);
}

int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}
