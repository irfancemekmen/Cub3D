/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_player.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:45 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/04 12:58:47 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
