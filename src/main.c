/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:59:24 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/09 16:36:50 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"
#include "../libft/libft.h"
#include "../minilibx/mlx.h"
#include <stdlib.h>

static void	init_data(t_data **data)
{
	*data = (t_data *)ft_malloc(sizeof(t_data));
	(*data)->player = (t_player *)ft_malloc(sizeof(t_player));
	(*data)->player->player_x = 0;
	(*data)->player->player_y = 0;
	(*data)->player->player_dir = 0;
	(*data)->map = (t_map *)ft_malloc(sizeof(t_map));
	(*data)->map->height = 0;
	(*data)->map->width = 0;
	(*data)->xpm = (t_xpm *)ft_malloc(sizeof(t_xpm));
	(*data)->xpm->no_texture = NULL;
	(*data)->xpm->so_texture = NULL;
	(*data)->xpm->we_texture = NULL;
	(*data)->xpm->ea_texture = NULL;
	(*data)->xpm->floor[0] = -1;
	(*data)->xpm->floor[1] = -1;
	(*data)->xpm->floor[2] = -1;
	(*data)->xpm->ceiling[0] = -1;
	(*data)->xpm->ceiling[1] = -1;
	(*data)->xpm->ceiling[2] = -1;
	(*data)->mlx = (t_mlx *)ft_malloc(sizeof(t_mlx));
	(*data)->mlx->mlx_ptr = NULL;
	(*data)->vector = (t_vector *)ft_malloc(sizeof(t_vector));
	(*data)->keys = (t_keys *)ft_malloc(sizeof(t_keys));
}

static void	error_message_utils(int flag)
{
	if (flag)
		ft_putstr_fd("Error: ", 2);
}

void	error_message(char *message, t_data *data, int flag)
{
	error_message_utils(flag);
	ft_putendl_fd(message, 2);
	if (data)
	{
		if (data->mlx)
		{
			if (data->mlx->win_ptr)
				mlx_destroy_window(data->mlx->mlx_ptr, data->mlx->win_ptr);
			if (data->mlx->image)
				mlx_destroy_image(data->mlx->mlx_ptr, data->mlx->image);
			if (data->mlx->no_xpm)
				mlx_destroy_image(data->mlx->mlx_ptr, data->mlx->no_xpm);
			if (data->mlx->so_xpm)
				mlx_destroy_image(data->mlx->mlx_ptr, data->mlx->so_xpm);
			if (data->mlx->ea_xpm)
				mlx_destroy_image(data->mlx->mlx_ptr, data->mlx->ea_xpm);
			if (data->mlx->we_xpm)
				mlx_destroy_image(data->mlx->mlx_ptr, data->mlx->we_xpm);
			if (data->mlx->mlx_ptr)
				mlx_destroy_display(data->mlx->mlx_ptr);
			free(data->mlx->mlx_ptr);
		}
		free_list();
	}
	exit(1);
}

int	main(int ac, char **av)
{
	t_data	*data;

	if (ac != 2)
		error_message("Usage: ./cub3d <map.cub>", NULL, 1);
	init_data(&data);
	is_valid_map(av[1], data);
	get_map(av[1], data);
	init_mlx(data);
}
