/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:41 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/08 13:39:24 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdlib.h>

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
				error_message("invalid character", data, 1);
			if (data->map->map[y][x] == '0')
			{
				if (y == 0 || wall_or_floor(data, (y - 1), x))
					error_message("Map is not surrounded by wallsa", data, 1);
				else if (wall_or_floor(data, (y + 1), x))
					error_message("Map is not surrounded by wallsb", data, 1);
				else if (x == 0 || wall_or_floor(data, y, (x - 1)))
					error_message("Map is not surrounded by wallsc", data, 1);
				else if (wall_or_floor(data, y, (x + 1)))
					error_message("Map is not surrounded by wallsd", data, 1);
			}
		}
	}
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
	if (data->map->width > (int)ft_strlen(line))
	{
		j = (int)ft_strlen(line);
		while (j < data->map->width - 1)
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

void	get_map(const char *filename, t_data *data)
{
	int	fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_message("Failed to open map file", data, 1);
	data->map->map = (char **)ft_malloc(sizeof(char *) * (data->map->height
				+ 1));
	read_map_line(fd, data);
	check_walls(data);
	player_position(data);
	close(fd);
}
