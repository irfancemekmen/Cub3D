/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 12:45:50 by iekmen            #+#    #+#             */
/*   Updated: 2025/11/24 15:26:50 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <math.h>

static void	draw_vertical(t_data *data, int x, t_ray *ray)
{
	int	y;
	int	color;
	int	ceiling;
	int	floor;

	ceiling = create_rgb(data->xpm->ceiling[0], data->xpm->ceiling[1],
		data->xpm->ceiling[2]);
	floor = create_rgb(data->xpm->floor[0], data->xpm->floor[1],
		data->xpm->floor[2]);
	y = 0;
	while (y < ray->draw_start)
	{
		put_pixel(data, x, y, ceiling);
		y++;
	}
	while (y <= ray->draw_end)
	{
		ray->tex_y = (int)ray->tex_pos & 255;
		ray->tex_pos += ray->tex_step;
		color = get_texture_color(data, ray->tex_num, ray->tex_x, ray->tex_y);
		put_pixel(data, x, y, color);
		y++;
	}
	while (y < HEIGHT)
	{
		put_pixel(data, x, y, floor);
		y++;
	}
}

static void	calcu_text_map(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
		ray->wall_x = data->player->player_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = data->player->player_x + ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->tex_x = (int)(ray->wall_x * 128);
	if (ray->side == 0 && ray->ray_dir_x > 0)
		ray->tex_x = 128 - ray->tex_x - 1;
	if (ray->side == 1 && ray->ray_dir_y < 0)
		ray->tex_x = 128 - ray->tex_x - 1;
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
	ray->tex_step = 128 / ray->line_height;
	ray->tex_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2) * ray->tex_step;
}

static void	calcu_wall_dist(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->map_x - data->player->player_x + (1 - ray->step_x) / 2) / ray->ray_dir_x;
	else
		ray->perp_wall_dist = (ray->map_y - data->player->player_y + (1 - ray->step_y) / 2) / ray->ray_dir_y;
	ray->line_height = (int)(HEIGHT / ray->perp_wall_dist);
	ray->draw_start = -ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
}

static void	dda_work(t_data *data, t_ray *ray)
{
	while (ray->hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)	//neresi daha yakın ona bakıyor (yataya mı dikeye mi çarpacak)
		{
			ray->side_dist_x += ray->delta_dist_x;	// eğer duvara çarpmadıysam delta kadar ekliyorum
			ray->map_x += ray->step_x;				// diğer gride geçmek için koordinat güncelliyorum
			ray->side = 0;							// ---------buraya bak
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (data->map->map[ray->map_y][ray->map_x] == '1' || data->map->map[ray->map_y][ray->map_x] == ' ')
			ray->hit = 1;			// duvara çarptım döngüyü boz.
	}
}

static void	init_ray(t_data *data, t_ray *ray, int x)
{
	ray->cam_x = (2 * x / (double)WIDTH) - 1;	// yolladığımız ışının planedeki konumu
	ray->ray_dir_x = data->vector->dir_x + data->vector->plane_x * ray->cam_x;	// ışının x'teki doğrultusu
	ray->ray_dir_y = data->vector->dir_y + data->vector->plane_y * ray->cam_x;	// ışının y'deki doğrultusu
	ray->map_x = (int)data->player->player_x;	// oyuncunun int türünden konumu
	ray->map_y = (int)data->player->player_y;	// oyuncunun int türünden konumu
	ray->delta_dist_x = fabs(1 / ray->ray_dir_x);	// x'e göre hipotenüs
	ray->delta_dist_y = fabs(1 / ray->ray_dir_y);	// y'ye göre hipotenüs
	ray->hit = 0;	// duvara çarpma flag'i
	if (ray->ray_dir_x < 0)	// ışın sağa mı sola doğrumu kontrolü
	{
		ray->step_x = -1;	// ışının sağa sola göre bir sonraki gride geçmesi için gereken adım
		ray->side_dist_x = (data->player->player_x - ray->map_x) * ray->delta_dist_x;	// ışının yatayda çarpacağı koordinata uzaklığı
	}
	else
	{
		ray->step_x = 1;	// ışının sağa sola göre bir sonraki gride geçmesi için gereken adım
		ray->side_dist_x = (ray->map_x + 1 - data->player->player_x) * ray->delta_dist_x;	// ışının yatayda çarpacağı koordinata uzaklığı
	}
	if (ray->ray_dir_y < 0)	// ışının yukarı mı aşşağı doğrumu kontrolü
	{
		ray->step_y = -1;	// ışının yukarı aşşağıya göre bir sonraki gride geçmesi için gereken adım
		ray->side_dist_y = (data->player->player_y - ray->map_y) * ray->delta_dist_y;	// ışının dikeyde çarpacağı koordinata uzaklığı
	}
	else
	{
		ray->step_y = 1;	// ışının yukarı aşşağıya göre bir sonraki gride geçmesi için gereken adım
		ray->side_dist_y = (ray->map_y + 1 - data->player->player_y) * ray->delta_dist_y;	// ışının dikeyde çarpacağı koordinata uzaklığı
	}
}

void	raycasting(t_data *data)
{
	t_ray	*ray;
	int		x;

	x = 0;
	while (x < WIDTH)
	{
		init_ray(data, ray, x);		//dda öncesi hesaplamalar
		dda_work(data, ray);		//dda işlemlerinin yapılacağı yer
		calcu_wall_dist(data, ray);	//duvara olan mesafe hesabı (perp_wall_dist)
		calcu_text_map(data, ray);
		draw_vertical(data, x, ray);
		x++;
	}
}