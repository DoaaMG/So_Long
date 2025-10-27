/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_window.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:24:50 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 19:02:15 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	close_window(void *param)
{
	free_game(param);
	exit(0);
	return (0);
}

int	key_hook(int keycode, void *param)
{
	t_game	*game;
	int		new_row;
	int		new_col;

	game = (t_game *)param;
	new_row = game->player_height;
	new_col = game->player_length;
	if (keycode == ESC_KEY)
		return (close_window(game));
	if (keycode == KEY_W || keycode == ARROW_UP)
		new_row--;
	else if (keycode == KEY_S || keycode == ARROW_DOWN)
		new_row++;
	else if (keycode == KEY_A || keycode == ARROW_LEFT)
		new_col--;
	else if (keycode == KEY_D || keycode == ARROW_RIGHT)
		new_col++;
	else
		return (0);
	if (new_row != game->player_height || new_col != game->player_length)
		move_player(game, new_row, new_col);
	return (0);
}

void	init_game_window(t_game *game)
{
	int	max_width;
	int	max_height;

	game->mlx = mlx_init();
	if (!game->mlx)
		exit(1);
	mlx_get_screen_size(game->mlx, &max_width, &max_height);
	if (game->length * WIDTH > max_width)
		game->length = max_width / WIDTH;
	if (game->height * HEIGHT > max_height)
		game->height = max_height / HEIGHT;
	game->window = mlx_new_window(game->mlx, game->length * WIDTH, game->height
			* HEIGHT, "so_long");
	mlx_hook(game->window, 2, 1L << 0, key_hook, game);
	mlx_loop(game->mlx);
}
