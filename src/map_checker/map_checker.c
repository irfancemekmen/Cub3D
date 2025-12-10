/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:14 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/10 13:38:50 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdlib.h>

char	*set_texture(char *line)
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

static void	map_len_process(char *line, t_data *data, int fd)
{
	if (line[0] != '\n' && is_need_trim(line))
	{
		free(line);
		get_next_line(fd, 1);
		error_message("Invalid configuration line before map section.", data,
			1);
	}
	if ((int)ft_strlen(line) > data->map->width)
		data->map->width = ft_strlen(line);
	if (line[0] != '\n')
		data->map->height++;
}

static int	handle_before_map(char **line, t_data *data, int *flag, int fd)
{
	char	*trim;

	trim = skip_spaces(*line);
	if (trim[0] == '\0' || trim[0] == '\n' || set_direction(data, trim)
		|| floor_or_color(data, trim, flag))
	{
		free(*line);
		*line = get_next_line(fd, *flag);
		if (*flag)
			error_message("Invalid RGB color format in map header.", data, 1);
		return (1);
	}
	return (0);
}

static void	map_len_check(int fd, t_data *data)
{
	char	*line;
	int		flag;
	int		map_start;

	flag = 0;
	map_start = 0;
	line = get_next_line(fd, flag);
	while (line)
	{
		if (!map_start)
		{
			if (handle_before_map(&line, data, &flag, fd))
				continue ;
			map_start = 1;
		}
		map_len_process(line, data, fd);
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
		error_message("Invalid map filename.", data, 1);
	line = ft_strchr(filename, '.');
	if (!line || ft_strcmp(line, ".cub") != 0)
		error_message("Invalid map file extension. Expected .cub", data, 1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_message("Failed to open map file", data, 1);
	map_len_check(fd, data);
	close(fd);
	if (data->xpm->floor[0] == -1 || data->xpm->ceiling[0] == -1
		|| !data->xpm->ea_texture || !data->xpm->no_texture
		|| !data->xpm->so_texture || !data->xpm->we_texture)
		error_message("Texture not loading", data, 1);
}
