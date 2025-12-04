/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_draw_color.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 15:27:19 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/04 13:20:03 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	put_pixel(t_data *data, int x, int y, int color)
{
	int	pixel_index;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	pixel_index = (y * data->mlx->size_line) + (x * (data->mlx->bbp / 8));
	*(int *)(data->mlx->img_data + pixel_index) = color;
}

int	get_texture_color(t_data *data, int tex_num, int tex_x, int tex_y)
{
	int	pixel_index;

	if (tex_num < 0 || tex_num > 3 || tex_x < 0 || tex_y < 0
		|| tex_x >= data->mlx->texture[tex_num].width
		|| tex_y >= data->mlx->texture[tex_num].height)
		return (0x000000);
	pixel_index = (tex_y * data->mlx->texture[tex_num].size_line)
		+ (tex_x * (data->mlx->texture[tex_num].bbp / 8));
	return (*(int *)(data->mlx->texture[tex_num].data + pixel_index));
}
