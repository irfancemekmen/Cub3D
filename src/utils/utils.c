/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   utils.c                                                       :+:      :+:    :+:    */
/*                                                               +:+ +:+
	+:+      */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>              +#+  +:+
	+#+         */
/*                                                           +#+#+#+#+#+
	+#+            */
/*   Created: 2025/10/11 12:41:44 by iekmen                       #+#    #+#              */
/*   Updated: 2025/10/11 12:41:44 by iekmen                      ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "../../include/cub3d.h"
#include "../../libft/libft.h"
#include <stdlib.h>

static void	fc_atoi_util(int *res, const char **str, t_data *data)
{
	if ((**str) >= '0' && (**str) <= '9')
	{
		(*res) = ((*res) * 10) + ((**str) - '0');
		(*str)++;
	}
	else
		error_message("Not digit!", data);
}

int	fc_atoi(const char *str, t_data *data, int *flag)
{
	int	res;

	res = 0;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '-')
	{
		(*flag) = 1;
		return (-1);
	}
	while (*str != '\n')
	{
		while (*str == 32)
			str++;
		if (*str == ',')
			break ;
		else
			fc_atoi_util(&res, &str, data);
	}
	return (res);
}

int	check_all_character(char c)
{
	if (c != 'N' && c != 'S' && c != 'W' && c != 'E' && c != '1' && c != '0'
		&& c != ' ')
		return (1);
	return (0);
}

int	wall_or_floor(t_data *data, int y, int x)
{
	if (!data->map->map[y]) // haritanın dışına 0 konulduğunda y + 1 bakmaka çalıştığı için seg yiyordu.
		return (1);
	if (data->map->map[y][x] == '1' || data->map->map[y][x] == 'N'
		|| data->map->map[y][x] == 'S' || data->map->map[y][x] == 'W'
		|| data->map->map[y][x] == 'E' || data->map->map[y][x] == '0')
		return (0);
	return (1);
}

int	is_need_trim(char *line)
{
	int	i;

	i = 0;
	if (!ft_strncmp(line, "NO ", 3) || !ft_strncmp(line, "SO ", 3)
		|| !ft_strncmp(line, "WE ", 3) || !ft_strncmp(line, "EA ", 3))
		return (1);
	else if (!ft_strncmp(line, "F ", 2) || !ft_strncmp(line, "C ", 1))
		return (1);
	else if (line[0] == '\n')
		return (1);
	else
	{
		while (line[i] && line[i] != '\n')
			i++;
		line[i] = '\0';
	}
	return (0);
}
