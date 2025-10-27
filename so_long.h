/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 18:23:42 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 19:09:32 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "ft_printf/ft_printf.h"
# include "get_next_line/get_next_line.h"
# include "libft/libft.h"
# include "mlx.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define WIDTH 64
# define HEIGHT 64

# define IMG_WALL "img/wall.xpm"
# define IMG_FLOOR "img/floor.xpm"
# define IMG_COIN "img/collectible.xpm"
# define IMG_EXIT "img/batmobile.xpm"
# define IMG_LABOUBOU "img/laboubou.xpm"
# define IMG_BATMAN "img/batman.xpm"
# define IMG_MAXLEVILAIN "img/maxlevilain.xpm"

# define CROSS 17
# define ESC_KEY 65307
# define ARROW_UP 65362
# define ARROW_DOWN 65364
# define ARROW_LEFT 65361
# define ARROW_RIGHT 65363

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100

typedef struct s_coords
{
	int		x;
	int		y;
	int		img;
}			t_coords;

typedef struct s_game
{
	char	**map;
	int		height;
	int		length;
	int		player_height;
	int		player_length;
	int		enemy_height;
	int		enemy_length;
	int		collectibles;
	int		exit_count;
	int		moves_count;
	int		exit_height;
	int		exit_length;

	void	*mlx;
	void	*window;
	void	*wall;
	void	*floor;
	void	*exit;
	void	*img_collectible;
	void	*player_batman;
	void	*player_laboubou;
	void	*enemy_maxlevilain;

}			t_game;

void		init_game_data(t_game *game);
void		set_player_position(t_game *game, char **map);
int			load_textures(t_game *game);
int			validate_game_data(t_game *game);
int			parse_return(char *file, t_game *game);
void		init_game_window(t_game *game);
int			key_hook(int keycode, void *param);
int			check_map_chars(char c);
int			check_all_chars(char **map);
int			is_rectangular(char **map, t_game *game);
int			check_walls(char **map, t_game *game);
char		**read_map(char *file, int height);
int			get_height(char **map);
int			get_line_length(char *line);
int			all_target_accessible(char **map, char **copy_map);
char		**copy_map(char **map, int height);
void		free_map(char **map);
int			check_path_validity(char **map);
int			msg_error(char *message);
int			count_lines(char *filename);
int			find_player(char **map, int *x, int *y);
int			check_elements(char **map, t_game *game);
int			close_window(void *param);
int			on_key(int keycode, void *param);
void		dessine_map(t_game *game);
void		free_game(t_game *game);
void		render_map(t_game *game);
void		move_player(t_game *game, int new_row, int new_col);
void		destroy_img(t_game *game);
#endif
