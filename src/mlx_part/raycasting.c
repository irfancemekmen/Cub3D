/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:58:48 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/04 12:58:49 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <math.h>

static void	dda_work(t_data *data, t_ray *ray)
{
	while (ray->hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (data->map->map[ray->map_y][ray->map_x] == '1'
			|| data->map->map[ray->map_y][ray->map_x] == ' ')
			ray->hit = 1;
	}
}

static void	calcu_side_dist(t_data *data, t_ray *ray)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (data->player->player_x - ray->map_x)
			* ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1 - data->player->player_x)
			* ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (data->player->player_y - ray->map_y)
			* ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1 - data->player->player_y)
			* ray->delta_dist_y;
	}
}

static void	init_ray(t_data *data, t_ray *ray, int x)
{
	ray->cam_x = (2 * x / (double)WIDTH) - 1;
	ray->ray_dir_x = data->vector->dir_x + data->vector->plane_x * ray->cam_x;
	ray->ray_dir_y = data->vector->dir_y + data->vector->plane_y * ray->cam_x;
	ray->map_x = floor(data->player->player_x);
	ray->map_y = floor(data->player->player_y);
	ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
	ray->hit = 0;
}

void	raycasting(t_data *data)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WIDTH)
	{
		init_ray(data, &ray, x);
		calcu_side_dist(data, &ray);
		dda_work(data, &ray);
		calcu_wall_dist(data, &ray);
		calcu_text_map(data, &ray);
		draw_vertical(data, x, &ray);
		x++;
	}
}
