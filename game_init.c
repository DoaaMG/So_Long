/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:26:15 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 17:57:19 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_game_data(t_game *game)
{
	game->map = NULL;
	game->height = 0;
	game->length = 0;
	game->player_height = -1;
	game->player_length = -1;
	game->collectibles = 0;
	game->exit_count = 0;
	game->moves_count = 0;
	game->window = NULL;
}

int	validate_game_data(t_game *game)
{
	if (is_rectangular(game->map, game))
		return (0);
	if (check_walls(game->map, game))
		return (0);
	if (check_elements(game->map, game))
		return (0);
	if (!check_path_validity(game->map))
		return (0);
	if (game->player_height < 0 || game->player_length < 0)
		return (0);
	return (1);
}

int	reload_map(t_game *game, char *filename)
{
	free_map(game->map);
	game->map = NULL;
	game->height = count_lines(filename);
	if (game->height == 0)
		return (msg_error("Error\nCannot read file"));
	game->map = read_map(filename, game->height);
	if (!game->map)
		return (msg_error("Error\nCannot read map"));
	if (is_rectangular(game->map, game))
		return (msg_error("Error\nMap is not rectangular"));
	if (check_walls(game->map, game))
		return (msg_error("Error\nMap is not surrounded by walls"));
	if (check_all_chars(game->map))
		return (msg_error("Error\nInvalid characters in map"));
	if (check_elements(game->map, game))
		return (msg_error("Error\nInvalid elements (need 1P, 1+E, 1+C)"));
	if (!check_path_validity(game->map))
		return (msg_error("Error\nNo valid path from player to exit"));
	set_player_position(game, game->map);
	return (0);
}
