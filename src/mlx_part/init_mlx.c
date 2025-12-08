/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:02 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/08 12:45:38 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../minilibx/mlx.h"

static void	load_textures(t_data *data)
{
	int	i;

	i = 0;
	data->mlx->texture[0].data = mlx_get_data_addr(data->mlx->no_xpm,
			&data->mlx->texture[0].bbp, &data->mlx->texture[0].size_line,
			&data->mlx->texture[0].endian);
	data->mlx->texture[1].data = mlx_get_data_addr(data->mlx->so_xpm,
			&data->mlx->texture[1].bbp, &data->mlx->texture[1].size_line,
			&data->mlx->texture[1].endian);
	data->mlx->texture[2].data = mlx_get_data_addr(data->mlx->we_xpm,
			&data->mlx->texture[2].bbp, &data->mlx->texture[2].size_line,
			&data->mlx->texture[2].endian);
	data->mlx->texture[3].data = mlx_get_data_addr(data->mlx->ea_xpm,
			&data->mlx->texture[3].bbp, &data->mlx->texture[3].size_line,
			&data->mlx->texture[3].endian);
	while (i < 4)
	{
		data->mlx->texture[i].width = 128;
		data->mlx->texture[i].height = 128;
		i++;
	}
}

void	render(t_data *data)
{
	raycasting(data);
	mlx_put_image_to_window(data->mlx->mlx_ptr, data->mlx->win_ptr,
		data->mlx->image, 0, 0);
}

static void	init_mlx_v2(t_data *data)
{
	load_textures(data);
	init_player(data);
	render(data);
	mlx_hook(data->mlx->win_ptr, 2, 1L << 0, key_press, data);
	mlx_hook(data->mlx->win_ptr, 3, 1L << 1, key_release, data);
	mlx_hook(data->mlx->win_ptr, 17, 0, close_window, data);
	mlx_loop_hook(data->mlx->mlx_ptr, game_loop, data);
	mlx_loop(data->mlx->mlx_ptr);
}

static void	texture_init(t_data *data)
{
	int	x;
	int	y;

	if (data->xpm->no_texture && data->xpm->so_texture && data->xpm->ea_texture
		&& data->xpm->we_texture)
	{
		data->mlx->no_xpm = mlx_xpm_file_to_image(data->mlx->mlx_ptr,
				data->xpm->no_texture, &y, &x);
		data->mlx->so_xpm = mlx_xpm_file_to_image(data->mlx->mlx_ptr,
				data->xpm->so_texture, &y, &x);
		data->mlx->we_xpm = mlx_xpm_file_to_image(data->mlx->mlx_ptr,
				data->xpm->we_texture, &y, &x);
		data->mlx->ea_xpm = mlx_xpm_file_to_image(data->mlx->mlx_ptr,
				data->xpm->ea_texture, &y, &x);
	}
	if (!data->mlx->no_xpm || !data->mlx->so_xpm || !data->mlx->we_xpm
		|| !data->mlx->ea_xpm)
		error_message("mlx_xpm_image failed", data, 1);
}

void	init_mlx(t_data *data)
{
	t_mlx	*mlx;

	mlx = data->mlx;
	mlx->mlx_ptr = mlx_init();
	if (!mlx->mlx_ptr)
		error_message("MLX init failed", data, 1);
	texture_init(data);
	mlx->image = mlx_new_image(mlx->mlx_ptr, WIDTH, HEIGHT);
	if (!mlx->image)
		error_message("mlx functions failed", data, 1);
	mlx->img_data = mlx_get_data_addr(mlx->image, &mlx->bbp, &mlx->size_line,
			&mlx->endian);
	if (!mlx->img_data)
		error_message("mlx functions failed", data, 1);
	mlx->win_ptr = mlx_new_window(mlx->mlx_ptr, WIDTH, HEIGHT, "Cub3D");
	if (!mlx->win_ptr)
		error_message("mlx functions failed", data, 1);
	data->xpm->rgb_ceiling = create_rgb(data->xpm->ceiling[0],
			data->xpm->ceiling[1], data->xpm->ceiling[2]);
	data->xpm->rgb_floor = create_rgb(data->xpm->floor[0], data->xpm->floor[1],
			data->xpm->floor[2]);
	init_mlx_v2(data);
}
