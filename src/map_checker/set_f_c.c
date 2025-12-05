/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_f_c.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:11 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/05 15:56:22 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"

static int	rgb_control(int rgb, int *flag)
{
	if (rgb >= 0 && rgb <= 255)
		return (0);
	(*flag) = 1;
	return (1);
}

static void	set_floor(t_data *data, char *line, int *flag)
{
	line++;
	line++;
	data->xpm->floor[0] = fc_atoi(line, data, flag);
	if (data->xpm->floor[0] == -1 || rgb_control(data->xpm->floor[0], flag))
		return ;
	while (*line != ',')
		line++;
	data->xpm->floor[1] = fc_atoi(line + 1, data, flag);
	if (data->xpm->floor[1] == -1 || rgb_control(data->xpm->floor[1], flag))
		return ;
	line++;
	while (*line != ',')
		line++;
	data->xpm->floor[2] = fc_atoi(line + 1, data, flag);
	if (data->xpm->floor[2] == -1 || rgb_control(data->xpm->floor[2], flag))
		return ;
}

static void	set_ceiling(t_data *data, char *line, int *flag)
{
	line++;
	line++;
	data->xpm->ceiling[0] = fc_atoi(line, data, flag);
	if (data->xpm->ceiling[0] == -1 || rgb_control(data->xpm->ceiling[0], flag))
		return ;
	while (*line != ',')
		line++;
	data->xpm->ceiling[1] = fc_atoi(line + 1, data, flag);
	if (data->xpm->ceiling[1] == -1 || rgb_control(data->xpm->ceiling[1], flag))
		return ;
	line++;
	while (*line != ',')
		line++;
	data->xpm->ceiling[2] = fc_atoi(line + 1, data, flag);
	if (data->xpm->ceiling[2] == -1 || rgb_control(data->xpm->ceiling[2], flag))
		return ;
}

int	floor_or_color(t_data *data, char *line, int *flag)
{
	if (!ft_strncmp(line, "F ", 2))
	{
		set_floor(data, line, flag);
		return (1);
	}
	else if (!ft_strncmp(line, "C ", 2))
	{
		set_ceiling(data, line, flag);
		return (1);
	}
	return (0);
}

int	set_direction(t_data *data, char *line)
{
	if (!ft_strncmp(line, "NO ", 3) && !data->xpm->no_texture)
	{
		line += 3;
		data->xpm->no_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "SO ", 3) && !data->xpm->so_texture)
	{
		line += 3;
		data->xpm->so_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "WE ", 3) && !data->xpm->we_texture)
	{
		line += 3;
		data->xpm->we_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "EA ", 3) && !data->xpm->ea_texture)
	{
		line += 3;
		data->xpm->ea_texture = set_texture(line);
		return (1);
	}
	return (0);
}
