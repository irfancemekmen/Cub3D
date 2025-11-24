/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting-a.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 14:27:53 by iekmen            #+#    #+#             */
/*   Updated: 2025/11/24 15:31:56 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <math.h>
#include <stdio.h>

// void	move_player_w(t_data *data)
// {
// 	double	new_x;
// 	double	new_y;
	
// 	new_x = data->player->player_x + data->vector->dir_x * MOVE_SPEED;
// 	new_y = data->player->player_y + data->vector->dir_y * MOVE_SPEED;
// 	if (data->map->map[(int)new_y][(int)new_x] != '1' &&
// 		data->map->map[(int)new_y][(int)new_x] != ' ')
// 	{
// 		data->player->player_x = new_x;
// 		data->player->player_y = new_y;
// 	}
// }

// void	move_player_s(t_data *data)
// {
// 	double	new_x;
// 	double	new_y;
	
// 	new_x = data->player->player_x - data->vector->dir_x * MOVE_SPEED;
// 	new_y = data->player->player_y - data->vector->dir_y * MOVE_SPEED;
// 	if (data->map->map[(int)new_y][(int)new_x] != '1' &&
// 		data->map->map[(int)new_y][(int)new_x] != ' ')
// 	{
// 		data->player->player_x = new_x;
// 		data->player->player_y = new_y;
// 	}
// }

// void	move_player_a(t_data *data)
// {
// 	double	new_x;
// 	double	new_y;

// 	new_x = data->player->player_x + data->vector->dir_y * MOVE_SPEED;
// 	new_y = data->player->player_y - data->vector->dir_x * MOVE_SPEED;
// 	if (data->map->map[(int)new_y][(int)new_x] != '1' && 
// 	    data->map->map[(int)new_y][(int)new_x] != ' ')
// 	{
// 	    data->player->player_x = new_x;
// 	    data->player->player_y = new_y;
// 	}
// }

// void	move_player_d(t_data *data)
// {
// 	double	new_x;
// 	double	new_y;
	
// 	new_x = data->player->player_x - data->vector->dir_y * MOVE_SPEED;
// 	new_y = data->player->player_y + data->vector->dir_x * MOVE_SPEED;
// 	if (data->map->map[(int)new_y][(int)new_x] != '1' && 
// 	    data->map->map[(int)new_y][(int)new_x] != ' ')
// 	{
// 	    data->player->player_x = new_x;
// 	    data->player->player_y = new_y;
// 	}
// }

// void	move_player_r(t_data *data)
// {
// 	double	old_dir_x;
// 	double	old_plane_x;
	
// 	old_dir_x = data->vector->dir_x;
// 	data->vector->dir_x = data->vector->dir_x * cos(ROT_SPEED) - data->vector->dir_y * sin(ROT_SPEED);
// 	data->vector->dir_y = old_dir_x * sin(ROT_SPEED) + data->vector->dir_y * cos(ROT_SPEED);
// 	old_plane_x = data->vector->plane_x;
// 	data->vector->plane_x = data->vector->plane_x * cos(ROT_SPEED) - data->vector->plane_y * sin(ROT_SPEED);
// 	data->vector->plane_y = old_plane_x * sin(ROT_SPEED) + data->vector->plane_y * cos(ROT_SPEED);
// }

// void	move_player_l(t_data *data)
// {
// 	double	old_dir_x;
// 	double	old_plane_x;
	
// 	old_dir_x = data->vector->dir_x;
// 	data->vector->dir_x = data->vector->dir_x * cos(-ROT_SPEED) - data->vector->dir_y * sin(-ROT_SPEED);
// 	data->vector->dir_y = old_dir_x * sin(-ROT_SPEED) + data->vector->dir_y * cos(-ROT_SPEED);
// 	old_plane_x = data->vector->plane_x;
// 	data->vector->plane_x = data->vector->plane_x * cos(-ROT_SPEED) - data->vector->plane_y * sin(-ROT_SPEED);
// 	data->vector->plane_y = old_plane_x * sin(-ROT_SPEED) + data->vector->plane_y * cos(-ROT_SPEED);
// }

// void	move_player(t_data *data, int keycode)
// {
// 	if (keycode == KEY_W)
// 		move_player_w(data);
// 	else if (keycode == KEY_S)
// 		move_player_s(data);
// 	else if (keycode == KEY_A)
// 		move_player_a(data);
// 	else if (keycode == KEY_D)
// 		move_player_d(data);
// 	else if (keycode == KEY_RIGHT)
// 		move_player_r(data);
// 	else if (keycode == KEY_LEFT)
// 		move_player_l(data);
// }

static void	init_ray_v2(t_data *data, t_ray *ray)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (data->player->player_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - data->player->player_x) * ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (data->player->player_y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - data->player->player_y) * ray->delta_dist_y;
	}
}

static void	init_ray(t_data *data, t_ray *ray, int x)
{
	ray->cam_x = 2 * x / (double)WIDTH - 1;
	ray->ray_dir_x = data->vector->dir_x + data->vector->plane_x * ray->cam_x;
	ray->ray_dir_y = data->vector->dir_y + data->vector->plane_y * ray->cam_x;
	ray->map_x = (int)data->player->player_x;
	ray->map_y = (int)data->player->player_y;
	ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
	ray->hit = 0;
	init_ray_v2(data, ray);
}

static void	perform_dda(t_data *data, t_ray *ray)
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
		if (ray->map_x < 0 || ray->map_y < 0 || !data->map->map ||
			!data->map->map[ray->map_y] || ray->map_x >= (int)ft_strlen(data->map->map[ray->map_y]) ||
			data->map->map[ray->map_y][ray->map_x] == '1' ||
			data->map->map[ray->map_y][ray->map_x] == ' ')
		{
			ray->hit = 1;
		}
	}
}

static void	calculate_wall_distance(t_data *data, t_ray *ray)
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

static void	calculate_texture_mapping(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
		ray->wall_x = data->player->player_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = data->player->player_x + ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->tex_x = (int)(ray->wall_x * 64);
	if (ray->side == 0 && ray->ray_dir_x > 0)
		ray->tex_x = 64 - ray->tex_x -1;
	if (ray->side == 1 && ray->ray_dir_y < 0)
		ray->tex_x = 64 - ray->tex_x - 1;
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
	ray->tex_step = 64.0 / ray->line_height;
	ray->tex_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2) * ray->tex_step;
}

static void	put_pixel(t_data *data, int x, int y, int color)
{
	int	pixel_index;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	pixel_index = (y * data->mlx->size_line) + (x * (data->mlx->bbp / 8));
	*(int*)(data->mlx->img_data + pixel_index) = color;
}

int get_texture_color(t_data *data, int tex_num, int tex_x, int tex_y)
{
    int pixel_index;
    
    if (tex_num < 0 || tex_num > 3 || tex_x < 0 || tex_x >= data->mlx->texture[tex_num].width ||
        tex_y < 0 || tex_y >= data->mlx->texture[tex_num].height)
        return (0x000000); // Black for out of bounds
    
    pixel_index = (tex_y * data->mlx->texture[tex_num].size_line) + (tex_x * (data->mlx->texture[tex_num].bbp / 8));
    return (*(int*)(data->mlx->texture[tex_num].data + pixel_index));
}

static void	draw_vertical_line(t_data *data, int x, t_ray *ray)
{
	int	y;
	int	color;
	int	ceiling;
	int	floor;
	
	ceiling = create_rgb(data->xpm->ceiling[0], data->xpm->ceiling[1], data->xpm->ceiling[2]);
	floor = create_rgb(data->xpm->floor[0], data->xpm->floor[1], data->xpm->floor[2]);
	y = 0;
	while (y < ray->draw_start)
    {
        put_pixel(data, x, y, ceiling);
        y++;
    }
    // Duvar çizimi (texture ile)
    while (y <= ray->draw_end)
    {
        ray->tex_y = (int)ray->tex_pos & 255; // 63 = 64-1, texture boyutu
        ray->tex_pos += ray->tex_step;
        color = get_texture_color(data, ray->tex_num, ray->tex_x, ray->tex_y);
        put_pixel(data, x, y, color);
        y++;
    }
    // Zemin çizimi
    while (y < HEIGHT)
    {
        put_pixel(data, x, y, floor);
        y++;
    }
}

void	raycasting(t_data *data)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x <= WIDTH)
	{
		init_ray(data, &ray, 1);
		perform_dda(data, &ray);
		calculate_wall_distance(data, &ray);
		calculate_texture_mapping(data, &ray);
		draw_vertical_line(data, x, &ray);
		x++;
	}
}