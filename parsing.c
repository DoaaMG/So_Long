/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:10:02 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 17:37:40 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_extension(const char *filename)
{
	size_t	len;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	if (ft_strncmp(filename + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

int	parse_return(char *file, t_game *game)
{
	if (!validate_extension(file))
		return (msg_error("Error\nMap file must have a .ber extension"));
	game->height = count_lines(file);
	if (game->height == 0)
		return (msg_error("Error\nCannot read file"));
	game->map = read_map(file, game->height);
	if (!game->map)
		return (msg_error("Error\nCannot read map"));
	if (is_rectangular(game->map, game))
		return (msg_error("Error\nMap is not rectangular"));
	if (check_walls(game->map, game))
		return (msg_error("Error\nMap is not surrounded by walls"));
	if (check_all_chars(game->map))
		return (msg_error("Error\nInvalid character in the map"));
	if (check_elements(game->map, game))
		return (msg_error("Error\nInvalid elements (need 1P, 1+E, 1+C)"));
	if (!check_path_validity(game->map))
		return (msg_error("Error\nNo valid path from player to exit"));
	return (0);
}

int	msg_error(char *msg)
{
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	return (1);
}
