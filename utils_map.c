/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 16:25:00 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 19:09:14 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_map_chars(char c)
{
	if (c != '0' && c != '1' && c != 'P' && c != 'E' && c != 'C' && c != 'X')
		return (1);
	return (0);
}

int	get_height(char **map)
{
	int	i;

	if (!map)
		return (0);
	i = 0;
	while (map[i])
		i++;
	return (i);
}

int	get_line_length(char *line)
{
	if (!line)
		return (0);
	return ((int)ft_strlen(line));
}

void	destroy_img(t_game *game)
{
	if (!game)
		return ;
	if (game->wall)
		mlx_destroy_image(game->mlx, game->wall);
	if (game->floor)
		mlx_destroy_image(game->mlx, game->floor);
	if (game->exit)
		mlx_destroy_image(game->mlx, game->exit);
	if (game->img_collectible)
		mlx_destroy_image(game->mlx, game->img_collectible);
	if (game->player_batman)
		mlx_destroy_image(game->mlx, game->player_batman);
	if (game->player_laboubou)
		mlx_destroy_image(game->mlx, game->player_laboubou);
	if (game->enemy_maxlevilain)
		mlx_destroy_image(game->mlx, game->enemy_maxlevilain);
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	destroy_img(game);
	if (game->mlx)
	{
		if (game->window)
			mlx_destroy_window(game->mlx, game->window);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map)
		free_map(game->map);
}
