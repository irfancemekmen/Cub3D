/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:12:50 by iekmen            #+#    #+#             */
/*   Updated: 2025/11/24 12:17:00 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../minilibx/mlx.h"
#include <stdlib.h>

int	key_press(int keycode, t_data *data)
{
	if (keycode == 65307)
		close_window(data);
	else if (keycode == 119)
		data->keys->w = 1;
	else if (keycode == 97)
		data->keys->a = 1;
	else if (keycode == 115)
		data->keys->s = 1;
	else if (keycode == 100)
		data->keys->d = 1;
	else if (keycode == 65361)
		data->keys->left = 1;
	else if (keycode == 65363)
		data->keys->right = 1;
	return (0);
}

int	key_release(int keycode, t_data *data)
{
	if (keycode == 119)
		data->keys->w = 0;
	else if (keycode == 97)
		data->keys->a = 0;
	else if (keycode == 115)
		data->keys->s = 0;
	else if (keycode == 100)
		data->keys->d = 0;
	else if (keycode == 65361)
		data->keys->left = 0;
	else if (keycode == 65363)
		data->keys->right = 0;
	return (0);
}

int	close_window(t_data *data)
{
	error_message("ESCLER GELDİ", data);
	return (1);
}

// int	game_loop(t_data *data)
// {
// 	if (data->keys->w)
// 		move_player(data, 119);
// 	if (data->keys->s)
// 		move_player(data, 115);
// 	if (data->keys->a)
// 		move_player(data, 97);
// 	if (data->keys->d)
// 		move_player(data, 100);
// 	if (data->keys->left)
// 		move_player(data, 65361);
// 	if (data->keys->right)
// 		move_player(data, 65363);
// 	render(data);
// 	return (0);
// }
