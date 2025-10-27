/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   afficher.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 21:24:28 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/21 21:31:13 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	affiche_joueur(t_game *game, int row, int col)
{
	if (game->collectibles == 0)
		mlx_put_image_to_window(game->mlx, game->window, game->player_laboubou,
			col * WIDTH, row * HEIGHT);
	else
		mlx_put_image_to_window(game->mlx, game->window, game->player_batman,
			col * WIDTH, row * HEIGHT);
}

void	affiche_ennemi(t_game *game, int row, int col)
{
	mlx_put_image_to_window(game->mlx, game->window, game->enemy_maxlevilain,
		col * WIDTH, row * HEIGHT);
}

static void	affiche_sprite(t_game *game, int row, int col)
{
	char	cell;

	cell = game->map[row][col];
	if (cell == 'P')
		affiche_joueur(game, row, col);
	else if (cell == 'C')
		mlx_put_image_to_window(game->mlx, game->window, game->img_collectible,
			col * WIDTH, row * HEIGHT);
	else if (cell == 'E')
	{
		if (game->collectibles == 0)
			mlx_put_image_to_window(game->mlx, game->window, game->exit, col
				* WIDTH, row * HEIGHT);
		else
			mlx_put_image_to_window(game->mlx, game->window, game->floor, col
				* WIDTH, row * HEIGHT);
	}
	else if (cell == 'X')
		affiche_ennemi(game, row, col);
	else if (cell == ' ' || cell == '\0')
		mlx_put_image_to_window(game->mlx, game->window, game->floor, col
			* WIDTH, row * HEIGHT);
	else
		mlx_put_image_to_window(game->mlx, game->window, game->floor, col
			* WIDTH, row * HEIGHT);
}

void	render_map(t_game *game)
{
	int		row;
	int		col;
	char	carre;

	mlx_clear_window(game->mlx, game->window);
	row = 0;
	while (row < game->height)
	{
		col = 0;
		while (col < game->length)
		{
			carre = game->map[row][col];
			if (carre == '1')
				mlx_put_image_to_window(game->mlx, game->window, game->wall, col
					* WIDTH, row * HEIGHT);
			else if (carre == '0')
				mlx_put_image_to_window(game->mlx, game->window, game->floor,
					col * WIDTH, row * HEIGHT);
			else
				affiche_sprite(game, row, col);
			col++;
		}
		row++;
	}
}
