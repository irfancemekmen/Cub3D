/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_player.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:45 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/11 13:09:16 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"

static void	init_player_ew(t_data *data)
{
	if (data->player->player_dir == 'E')
	{
		data->vector->dir_x = 1.0;
		data->vector->dir_y = 0.0;
		data->vector->plane_x = 0.0;
		data->vector->plane_y = 0.66;
	}
	else if (data->player->player_dir == 'W')
	{
		data->vector->dir_x = -1.0;
		data->vector->dir_y = 0.0;
		data->vector->plane_x = 0.0;
		data->vector->plane_y = -0.66;
	}
}

void	init_player(t_data *data)
{
	if (data->player->player_dir == 'N')
	{
		data->vector->dir_x = 0.0;
		data->vector->dir_y = -1.0;
		data->vector->plane_x = 0.66;
		data->vector->plane_y = 0.0;
	}
	else if (data->player->player_dir == 'S')
	{
		data->vector->dir_x = 0.0;
		data->vector->dir_y = 1.0;
		data->vector->plane_x = -0.66;
		data->vector->plane_y = 0.0;
	}
	else if (data->player->player_dir == 'E' || data->player->player_dir == 'W')
		init_player_ew(data);
}

static void	player_position_v2(t_data *data, int x, int y, int *player_count)
{
	(*player_count)++;
	if ((*player_count) != 1)
		error_message("Map must have exactly one player position", data, 1);
	if (y == 0 || wall_or_floor(data, (y - 1), x))
		error_message("Player can not be in this position", data, 1);
	else if (wall_or_floor(data, (y + 1), x))
		error_message("Player can not be in this position", data, 1);
	else if (x == 0 || wall_or_floor(data, y, (x - 1)))
		error_message("Player can not be in this position", data, 1);
	else if (wall_or_floor(data, y, (x + 1)))
		error_message("Player can not be in this position", data, 1);
	data->player->player_x = (float)x + 0.5;
	data->player->player_y = (float)y + 0.5;
	data->player->player_dir = data->map->map[y][x];
}

void	player_position(t_data *data)
{
	int	y;
	int	x;
	int	player_count;

	y = -1;
	player_count = 0;
	while (data->map->map[++y])
	{
		x = -1;
		while (data->map->map[y][++x])
		{
			if (data->map->map[y][x] == 'N' || data->map->map[y][x] == 'S'
				|| data->map->map[y][x] == 'E' || data->map->map[y][x] == 'W')
				player_position_v2(data, x, y, &player_count);
		}
	}
	if (player_count == 0)
		error_message("Map must have exactly one player position", data, 1);
}
