/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 19:01:14 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/21 16:26:42 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	flood_fill(char **map, int i_height, int j_length)
{
	int	height;
	int	length;

	if (!map || !map[0])
		return ;
	height = get_height(map);
	length = get_line_length(map[0]);
	if (i_height < 0 || j_length < 0 || i_height >= height
		|| j_length >= length)
		return ;
	if (map[i_height][j_length] == '1' || map[i_height][j_length] == 'V')
		return ;
	map[i_height][j_length] = 'V';
	flood_fill(map, i_height + 1, j_length);
	flood_fill(map, i_height - 1, j_length);
	flood_fill(map, i_height, j_length + 1);
	flood_fill(map, i_height, j_length - 1);
}

int	all_target_accessible(char **map, char **copy_map)
{
	int	height;
	int	length;
	int	i;
	int	j;

	height = 0;
	length = 0;
	while (map[height])
		height++;
	length = ft_strlen(map[0]);
	i = 0;
	while (i < height)
	{
		j = 0;
		while (j < length)
		{
			if ((map[i][j] == 'E' || map[i][j] == 'C') && copy_map[i][j] != 'V')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_path_validity(char **map)
{
	int		height;
	char	**map_copy;
	int		result;
	int		i_height;
	int		j_length;

	height = 0;
	while (map[height])
		height++;
	map_copy = copy_map(map, height);
	if (!map_copy)
		return (1);
	if (!find_player(map_copy, &i_height, &j_length))
	{
		free_map(map_copy);
		return (1);
	}
	flood_fill(map_copy, i_height, j_length);
	result = all_target_accessible(map, map_copy);
	free_map(map_copy);
	return (result);
}
