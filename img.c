/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 14:18:47 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/20 14:17:20 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	charge_img(t_game *game, void **img, char *path)
{
	int	w;
	int	h;

	w = WIDTH;
	h = HEIGHT;
	*img = mlx_xpm_file_to_image(game->mlx, path, &w, &h);
	if (!(*img))
		return (1);
	return (0);
}

int	load_textures(t_game *game)
{
	if (charge_img(game, &game->wall, IMG_WALL))
		return (msg_error("Error\nLoad IMG_WALL\n"));
	if (charge_img(game, &game->floor, IMG_FLOOR))
		return (msg_error("Error\nLoad IMG_FLOOR\n"));
	if (charge_img(game, &game->exit, IMG_EXIT))
		return (msg_error("Error\nLoad IMG_EXIT\n"));
	if (charge_img(game, &game->player_batman, IMG_BATMAN))
		return (msg_error("Error\nLoad IMG_BATMAN\n"));
	if (charge_img(game, &game->player_laboubou, IMG_LABOUBOU))
		return (msg_error("Error\nLoad IMG_LABOUBOU\n"));
	if (charge_img(game, &game->enemy_maxlevilain, IMG_MAXLEVILAIN))
		return (msg_error("Error\nLoad IMG_MAXLEVILAIN\n"));
	if (charge_img(game, &game->img_collectible, IMG_COIN))
		return (msg_error("Error\nLoad IMG_COIN\n"));
	return (0);
}
