/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_wall_distance.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:05 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/04 13:20:03 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <math.h>

void	draw_vertical(t_data *data, int x, t_ray *ray)
{
	int	y;
	int	color;
	int	tex_h;

	y = 0;
	while (y < ray->draw_start)
	{
		put_pixel(data, x, y, data->xpm->rgb_ceiling);
		y++;
	}
	while (y <= ray->draw_end)
	{
		tex_h = data->mlx->texture[ray->tex_num].height;
		ray->tex_y = (int)ray->tex_pos;
		if (ray->tex_y < 0)
			ray->tex_y = 0;
		if (ray->tex_y >= tex_h)
			ray->tex_y = tex_h - 1;
		ray->tex_pos += ray->tex_step;
		color = get_texture_color(data, ray->tex_num, ray->tex_x, ray->tex_y);
		put_pixel(data, x, y, color);
		y++;
	}
	while (y < HEIGHT)
	{
		put_pixel(data, x, y, data->xpm->rgb_floor);
		y++;
	}
}

static void	set_texture_mapping(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			ray->tex_num = 3;
		else
			ray->tex_num = 2;
	}
	else
	{
		if (ray->ray_dir_y > 0)
			ray->tex_num = 1;
		else
			ray->tex_num = 0;
	}
	/* compute tex_step using actual texture height to avoid integer truncation */
	ray->tex_step = (double)data->mlx->texture[ray->tex_num].height
		/ (double)ray->line_height;
	ray->tex_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2)
		* ray->tex_step;
}

void	calcu_text_map(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
		ray->wall_x = data->player->player_y + ray->perp_wall_dist
			* ray->ray_dir_y;
	else
		ray->wall_x = data->player->player_x + ray->perp_wall_dist
			* ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	/* choose texture and compute tex mapping based on its size */
	set_texture_mapping(data, ray);
	{
		int tex_w;

		tex_w = data->mlx->texture[ray->tex_num].width;
		ray->tex_x = (int)(ray->wall_x * (double)tex_w);
		if (ray->side == 0 && ray->ray_dir_x > 0)
			ray->tex_x = tex_w - ray->tex_x - 1;
		if (ray->side == 1 && ray->ray_dir_y < 0)
			ray->tex_x = tex_w - ray->tex_x - 1;
	}
}

void	calcu_wall_dist(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->map_x - data->player->player_x
				+ (1 - ray->step_x) / 2) / ray->ray_dir_x;
	else
		ray->perp_wall_dist = (ray->map_y - data->player->player_y
				+ (1 - ray->step_y) / 2) / ray->ray_dir_y;
	ray->line_height = (int)(HEIGHT / ray->perp_wall_dist);
	ray->draw_start = -ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
}
