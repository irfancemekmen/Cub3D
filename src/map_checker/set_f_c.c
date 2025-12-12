/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_f_c.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:11 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/12 14:01:56 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"

char	*skip_spaces(char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;
	return (line);
}

static void	set_floor(t_data *data, char *line, int *flag)
{
	int	i;

	i = 0;
	line++;
	while (*line && i < 3)
	{
		if (read_rgb_value(&data->xpm->floor[i], &line, data, flag))
		{
			*flag = 1;
			return ;
		}
		if (*flag)
			return ;
		if (invalid_after_command(&line))
		{
			*flag = 1;
			return ;
		}
		i++;
	}
	if (set_floor_v2(line, flag, i))
		return ;
}

static void	set_ceiling(t_data *data, char *line, int *flag)
{
	int	i;

	i = 0;
	line++;
	while (*line && i < 3)
	{
		if (read_rgb_value(&data->xpm->ceiling[i], &line, data, flag))
		{
			*flag = 1;
			return ;
		}
		if (*flag)
			return ;
		if (invalid_after_command(&line))
		{
			*flag = 1;
			return ;
		}
		i++;
	}
	if (set_ceiling_v2(line, flag, i))
		return ;
}

int	floor_or_color(t_data *data, char *line, int *flag)
{
	if (!ft_strncmp(line, "F ", 2) && data->xpm->floor[0] == -1)
	{
		set_floor(data, line, flag);
		return (1);
	}
	else if (!ft_strncmp(line, "C ", 2) && data->xpm->ceiling[0] == -1)
	{
		set_ceiling(data, line, flag);
		return (1);
	}
	return (0);
}

int	set_direction(t_data *data, char *line)
{
	if (line[0] == 'N' && line[1] == 'O' && is_space(line[2])
		&& !data->xpm->no_texture)
	{
		data->xpm->no_texture = set_texture(skip_spaces(line + 2));
		return (1);
	}
	if (line[0] == 'S' && line[1] == 'O' && is_space(line[2])
		&& !data->xpm->so_texture)
	{
		data->xpm->so_texture = set_texture(skip_spaces(line + 2));
		return (1);
	}
	if (line[0] == 'W' && line[1] == 'E' && is_space(line[2])
		&& !data->xpm->we_texture)
	{
		data->xpm->we_texture = set_texture(skip_spaces(line + 2));
		return (1);
	}
	if (line[0] == 'E' && line[1] == 'A' && is_space(line[2])
		&& !data->xpm->ea_texture)
	{
		data->xpm->ea_texture = set_texture(skip_spaces(line + 2));
		return (1);
	}
	return (0);
}
