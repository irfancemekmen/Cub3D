/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   map_checker.c                                                 :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>              +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2025/10/11 12:04:09 by iekmen                       #+#    #+#              */
/*   Updated: 2025/10/11 12:04:09 by iekmen                      ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

static char	*set_texture(char *line)
{
	char	*str;
	int		i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	str = ft_malloc(i + 1);
	i = 0;
	while (line[i] && line[i] != '\n')
	{
		str[i] = line[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

static int	set_direction(t_data *data, char *line)
{
	if (!ft_strncmp(line, "NO", 2))
	{
		line += 3;
		data->xpm->no_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "SO", 2))
	{
		line += 3;
		data->xpm->so_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "WE", 2))
	{
		line += 3;
		data->xpm->we_texture = set_texture(line);
		return (1);
	}
	else if (!ft_strncmp(line, "EA", 2))
	{
		line += 3;
		data->xpm->ea_texture = set_texture(line);
		return (1);
	}
	return (0);
}

static void	map_len_check(int fd, t_data *data)
{
	char	*line;
	int		flag;
	int map_start;

	flag = 0;
	map_start = 0;
	line = get_next_line(fd, flag);
	while (line != NULL)
	{
		if(!map_start)
		{
			if (line[0] == '\n' || set_direction(data, line) || floor_or_color(data, line, &flag))
			{
				free(line);
				line = get_next_line(fd, flag);
				if (flag)
					error_message("RGB error", data);
				continue;
			}
			map_start = 1;
		}
		if(is_need_trim(line))
		{
			free(line);
			get_next_line(fd, 1);
			error_message("Map must be last section!", data);
		}
		if((int)ft_strlen(line) > data->map->width)
			data->map->width = ft_strlen(line);
		data->map->height++;
		free(line);
		line = get_next_line(fd, flag);
	}
}

void	is_valid_map(char *filename, t_data *data)
{
	char	*line;
	int		fd;
	int		filelen;

	filelen = ft_strlen(filename);
	if (filelen < 5)
		error_message("Invalid map filename.", data);
	line = ft_strchr(filename, '.');
	if (!line || ft_strcmp(line, ".cub") != 0)
		error_message("Invalid map file extension. Expected .cub", data);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_message("Failed to open map file", data);
	map_len_check(fd, data);
	close(fd);
}
