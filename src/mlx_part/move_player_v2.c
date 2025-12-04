/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player_v2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:54 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/04 12:58:55 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <math.h>

void	move_player_r(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->vector->dir_x;
	data->vector->dir_x = data->vector->dir_x * cos(ROT_SPEED)
		- data->vector->dir_y * sin(ROT_SPEED);
	data->vector->dir_y = old_dir_x * sin(ROT_SPEED) + data->vector->dir_y
		* cos(ROT_SPEED);
	old_plane_x = data->vector->plane_x;
	data->vector->plane_x = data->vector->plane_x * cos(ROT_SPEED)
		- data->vector->plane_y * sin(ROT_SPEED);
	data->vector->plane_y = old_plane_x * sin(ROT_SPEED) + data->vector->plane_y
		* cos(ROT_SPEED);
}

void	move_player_l(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->vector->dir_x;
	data->vector->dir_x = data->vector->dir_x * cos(-ROT_SPEED)
		- data->vector->dir_y * sin(-ROT_SPEED);
	data->vector->dir_y = old_dir_x * sin(-ROT_SPEED) + data->vector->dir_y
		* cos(-ROT_SPEED);
	old_plane_x = data->vector->plane_x;
	data->vector->plane_x = data->vector->plane_x * cos(-ROT_SPEED)
		- data->vector->plane_y * sin(-ROT_SPEED);
	data->vector->plane_y = old_plane_x * sin(-ROT_SPEED)
		+ data->vector->plane_y * cos(-ROT_SPEED);
}
