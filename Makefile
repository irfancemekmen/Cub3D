NAME = cub3d

CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBS = -Lmlx_linux -lmlx -lXext -lX11 -lm -lz

SRC_DIR = src/
INC_DIR = include/
OBJ_DIR = build/
LIBFT_DIR = libft/
MLX_DIR = minilibx/

SRC_FILES = main.c								\
			get_next_line/get_next_line.c		\
			map_checker/map_checker.c			\
			ft_malloc/ft_malloc.c				\
			ft_malloc/ft_malloc_util.c			\
			map_checker/set_f_c.c				\
			utils/utils.c						\
			utils/utils2.c						\
			utils/utils3.c						\
			parser/parser.c						\
			mlx_part/calculate_wall_distance.c	\
			mlx_part/init_mlx.c					\
			mlx_part/mlx_utils.c				\
			mlx_part/move_player.c				\
			mlx_part/move_player_v2.c			\
			mlx_part/raycasting.c				\
			mlx_part/set_draw_color.c			\
			mlx_part/set_player.c



SRCS = $(addprefix $(SRC_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJ_DIR), $(SRC_FILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR)
	@$(MAKE) -C $(MLX_DIR)
	@$(CC) $(CFLAGS) -I $(INC_DIR) -L $(LIBFT_DIR) -L $(MLX_DIR) -o $@ $^ -lft $(LIBS)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I $(INC_DIR) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(MAKE) -C $(MLX_DIR) clean
	@rm -rf $(OBJ_DIR)

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
