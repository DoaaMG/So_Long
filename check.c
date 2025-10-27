/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:12:02 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 16:29:28 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	is_rectangular(char **map, t_game *game)
{
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen(map[0]);
	game->length = len;
	while (map[i])
	{
		if (ft_strlen(map[i]) != len)
			return (1);
		i++;
	}
	game->height = i;
	return (0);
}

int	check_walls(char **map, t_game *game)
{
	int	i;
	int	j;

	j = 0;
	while (j < game->length)
	{
		if (map[0][j] != '1' || map[game->height - 1][j] != '1')
			return (1);
		j++;
	}
	i = 0;
	while (i < game->height)
	{
		if (map[i][0] != '1' || map[i][game->length - 1] != '1')
			return (1);
		i++;
	}
	return (0);
}

int	check_all_chars(char **map)
{
	int	i_height;
	int	j_length;

	i_height = 0;
	while (map[i_height])
	{
		j_length = 0;
		while (map[i_height][j_length])
		{
			if (check_map_chars(map[i_height][j_length]))
				return (1);
			j_length++;
		}
		i_height++;
	}
	return (0);
}

static void	count_line_elements(char *line, int current_line, t_game *game,
		int *player)
{
	int	j;

	j = 0;
	while (line[j])
	{
		if (line[j] == 'P')
		{
			(*player)++;
			game->player_height = current_line;
			game->player_length = j;
		}
		else if (line[j] == 'C')
			game->collectibles++;
		else if (line[j] == 'E')
		{
			game->exit_count++;
			game->exit_height = current_line;
			game->exit_length = j;
		}
		j++;
	}
}

int	check_elements(char **map, t_game *game)
{
	int	i;
	int	player;

	i = 0;
	player = 0;
	game->collectibles = 0;
	game->exit_count = 0;
	game->exit_height = -1;
	game->exit_length = -1;
	while (map[i])
	{
		count_line_elements(map[i], i, game, &player);
		i++;
	}
	if (player != 1 || game->collectibles < 1 || game->exit_count != 1)
		return (1);
	return (0);
}
