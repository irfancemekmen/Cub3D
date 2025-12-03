/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   raycasting.h                                                  :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: irfancemekmen <irfancemekmen@student.42istanbu        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 0005/10/27 15:08:54 by men                          #+#    #+#              */
/*   Updated: 2025/12/03 14:31:24 by irfancemekm                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

#include "cub3d.h"

typedef struct s_ray
{
	double		cam_x;
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_dist_x;
	double		delta_dist_y;
	int			hit;
	int			step_x;
	int			step_y;
	double		side_dist_x;
	double		side_dist_y;
	int			side;
	double		perp_wall_dist;
	int			line_height;
	int			draw_start;
	int			draw_end;
	double		wall_x;
	int			tex_x;
	int			tex_y;
	double		tex_pos;
	double		tex_step;
	int			tex_num;
}				t_ray;

void	raycasting(t_data *data);
void	put_pixel(t_data *data, int x, int y, int color);
int		get_texture_color(t_data *data, int tex_num, int tex_x, int tex_y);
void	calcu_wall_dist(t_data *data, t_ray *ray);
void	calcu_text_map(t_data *data, t_ray *ray);
void	draw_vertical(t_data *data, int x, t_ray *ray);
void	move_player_r(t_data *data);
void	move_player_l(t_data *data);





#endif