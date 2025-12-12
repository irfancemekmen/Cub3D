/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:58 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/10 17:15:14 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"

void	move_player_w(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player->player_x + data->vector->dir_x * MOVE_SPEED;
	new_y = data->player->player_y + data->vector->dir_y * MOVE_SPEED;
	if (data->map->map[(int)(new_y + W_DIST)][(int)(new_x + W_DIST)] != '1' &&
		data->map->map[(int)(new_y - W_DIST)][(int)(new_x - W_DIST)] != '1' &&
		data->map->map[(int)(new_y + W_DIST)][(int)(new_x - W_DIST)] != '1' &&
		data->map->map[(int)(new_y - W_DIST)][(int)(new_x + W_DIST)] != '1')
	{
		data->player->player_x = new_x;
		data->player->player_y = new_y;
	}
}

void	move_player_s(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player->player_x - data->vector->dir_x * MOVE_SPEED;
	new_y = data->player->player_y - data->vector->dir_y * MOVE_SPEED;
	if (data->map->map[(int)(new_y + W_DIST)][(int)(new_x + W_DIST)] != '1' &&
		data->map->map[(int)(new_y - W_DIST)][(int)(new_x - W_DIST)] != '1' &&
		data->map->map[(int)(new_y + W_DIST)][(int)(new_x - W_DIST)] != '1' &&
		data->map->map[(int)(new_y - W_DIST)][(int)(new_x + W_DIST)] != '1')
	{
		data->player->player_x = new_x;
		data->player->player_y = new_y;
	}
}

void	move_player_a(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player->player_x + data->vector->dir_y * MOVE_SPEED;
	new_y = data->player->player_y - data->vector->dir_x * MOVE_SPEED;
	if (data->map->map[(int)(new_y + W_DIST)][(int)(new_x + W_DIST)] != '1'
		&& data->map->map[(int)(new_y - W_DIST)][(int)(new_x - W_DIST)] != '1'
		&& data->map->map[(int)(new_y + W_DIST)][(int)(new_x - W_DIST)] != '1'
		&& data->map->map[(int)(new_y - W_DIST)][(int)(new_x + W_DIST)] != '1')
	{
		data->player->player_x = new_x;
		data->player->player_y = new_y;
	}
}

void	move_player_d(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player->player_x - data->vector->dir_y * MOVE_SPEED;
	new_y = data->player->player_y + data->vector->dir_x * MOVE_SPEED;
	if (data->map->map[(int)(new_y + W_DIST)][(int)(new_x + W_DIST)] != '1'
	&& data->map->map[(int)(new_y - W_DIST)][(int)(new_x - W_DIST)] != '1'
	&& data->map->map[(int)(new_y + W_DIST)][(int)(new_x - W_DIST)] != '1'
	&& data->map->map[(int)(new_y - W_DIST)][(int)(new_x + W_DIST)] != '1')
	{
		data->player->player_x = new_x;
		data->player->player_y = new_y;
	}
}
