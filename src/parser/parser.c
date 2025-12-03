/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   parser.c                                                      :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>              +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2025/10/11 14:54:13 by iekmen                       #+#    #+#              */
/*   Updated: 2025/10/11 14:54:13 by iekmen                      ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

static void	check_walls(t_data *data)
{
	int	y;
	int	x;

	y = -1;
	while (data->map->map[++y])
	{
		x = -1;
		while (data->map->map[y][++x])
		{
			if (check_all_character(data->map->map[y][x]))
				error_message("invalid character", data);
			if (data->map->map[y][x] == '0')
			{
				if (wall_or_floor(data, (y - 1), x))
					error_message("Map is not surrounded by walls", data);
				else if (wall_or_floor(data, (y + 1), x))
					error_message("Map is not surrounded by walls", data);
				else if (wall_or_floor(data, y, (x - 1)))
					error_message("Map is not surrounded by walls", data);
				else if (wall_or_floor(data, y, (x + 1)))
					error_message("Map is not surrounded by walls", data);
			}
		}
	}
}

static void	player_position(t_data *data)
{
	int y;
	int x;
	int player_count;

	y = -1;
	player_count = 0;
	while(data->map->map[++y])
	{
		x = -1;
		while(data->map->map[y][++x])
		{
			if(data->map->map[y][x] == 'N' || data->map->map[y][x] == 'S' 
				|| data->map->map[y][x] == 'E' || data->map->map[y][x] == 'W')
			{
				player_count++;
				if(player_count != 1)
					error_message("Map must have exactly one player position", data);
				data->player->player_x = (float)x + 0.5;
				data->player->player_y = (float)y + 0.5;
				data->player->player_dir = data->map->map[y][x];
			}
		}
	}
	if(player_count == 0)
		error_message("Map must have exactly one player position", data);
}
static void	fill_line_into_map(char *line, t_data *data, int i)
{
	int	j;

	j = 0;
	while (line[j] && line[j] != '\n')
	{
		data->map->map[i][j] = line[j];
		j++;
	}
	if(data->map->width > (int)ft_strlen(line))
	{
		j = (int)ft_strlen(line);
		while(j < data->map->width - 1)
			data->map->map[i][j++] = ' ';
	}
	data->map->map[i][j] = '\0';
}

static void	read_map_line(int fd, t_data *data)
{
	char	*line;
	int		i;

	i = 0;
	line = get_next_line(fd, 0);
	while (line != NULL)
	{
		if (is_need_trim(line))
		{
			free(line);
			line = get_next_line(fd, 0);
			continue ;
		}
		data->map->map[i] = ft_malloc(sizeof(char) * (data->map->width + 1));
		if (i < data->map->height)
		{
			fill_line_into_map(line, data, i);
			i++;
		}
		free(line);
		line = get_next_line(fd, 0);
	}
	data->map->map[i] = NULL;
}


void    get_map(const char *filename, t_data *data)
{
    int	fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_message("Failed to open map file", data);
	data->map->map = (char **)ft_malloc(sizeof(char *) * (data->map->height + 1));
	read_map_line(fd, data);
	check_walls(data);
	player_position(data);
	close(fd);
}
