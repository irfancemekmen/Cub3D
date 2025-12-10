/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 13:01:09 by iekmen            #+#    #+#             */
/*   Updated: 2025/12/10 14:12:15 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "define.h"
# include <unistd.h>

typedef struct s_malloc
{
	void			*ptr;
	struct s_malloc	*next;
}					t_malloc;

typedef struct s_map
{
	int				width;
	int				height;
	char			**map;
}					t_map;

typedef struct s_player
{
	float			player_x;
	float			player_y;
	char			player_dir;
}					t_player;

typedef struct s_xpm
{
	char			*no_texture;
	char			*so_texture;
	char			*we_texture;
	char			*ea_texture;
	int				floor[3];
	int				ceiling[3];
	int				rgb_ceiling;
	int				rgb_floor;
}					t_xpm;

typedef struct s_texture
{
	char			*data;
	int				width;
	int				height;
	int				bbp;
	int				size_line;
	int				endian;
}					t_texture;

typedef struct s_mlx
{
	void			*mlx_ptr;
	void			*win_ptr;
	void			*image;
	void			*no_xpm;
	void			*so_xpm;
	void			*we_xpm;
	void			*ea_xpm;
	char			*img_data;
	int				bbp;
	int				size_line;
	int				endian;
	t_texture		texture[4];
}					t_mlx;

typedef struct s_vector
{
	float			dir_x;
	float			dir_y;
	float			plane_x;
	float			plane_y;
}					t_vector;

typedef struct s_keys
{
	int				w;
	int				a;
	int				s;
	int				d;
	int				left;
	int				right;
}					t_keys;

typedef struct s_data
{
	t_map			*map;
	t_xpm			*xpm;
	t_mlx			*mlx;
	t_player		*player;
	t_vector		*vector;
	t_keys			*keys;
}					t_data;

# include "raycasting.h"

void				error_message(char *message, t_data *data, int flag);
void				is_valid_map(char *filename, t_data *data);
int					floor_or_color(t_data *data, char *line, int *flag);
char				*get_next_line(int fd, int flag);
void				*ft_malloc(size_t size);
void				free_list(void);
int					fc_atoi(const char *str, t_data *data, int *flag);
void				get_map(const char *filename, t_data *data);
int					check_all_character(char c);
int					wall_or_floor(t_data *data, int y, int x);
int					is_need_trim(char *line);
t_malloc			**ptr_struct(void);
int					key_press(int keycode, t_data *data);
int					key_release(int keycode, t_data *data);
int					close_window(t_data *data);
int					game_loop(t_data *data);
void				render(t_data *data);
void				init_mlx(t_data *data);
int					key_press(int keycode, t_data *data);
int					key_release(int keycode, t_data *data);
int					close_window(t_data *data);
int					game_loop(t_data *data);
void				move_player(t_data *data, int keycode);
void				init_player(t_data *data);
int					create_rgb(int r, int g, int b);
int					set_direction(t_data *data, char *line);
char				*set_texture(char *line);
void				player_position(t_data *data);
char				*skip_spaces(char *line);
int					invalid_after_command(char **line);
int					read_rgb_value(int *out, char **line, t_data *data,
						int *flag);
int					is_space(char c);

#endif
