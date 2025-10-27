/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 18:25:52 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 19:03:59 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	set_player_position(t_game *game, char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'P')
			{
				game->player_length = j;
				game->player_height = i;
				return ;
			}
			j++;
		}
		i++;
	}
}

int	find_player(char **map, int *x, int *y)
{
	int	i_height;
	int	j_length;
	int	height;
	int	length;

	height = get_height(map);
	length = get_line_length(map[0]);
	i_height = 0;
	while (i_height < height)
	{
		j_length = 0;
		while (j_length < length)
		{
			if (map[i_height][j_length] == 'P')
			{
				*x = i_height;
				*y = j_length;
				return (1);
			}
			j_length++;
		}
		i_height++;
	}
	printf("i_height: %d et j_length: %d\n", i_height, j_length);
	return (0);
}

static int	can_move(char target)
{
	if (target == '1')
		return (0);
	return (1);
}

static void	handle_special_cases(t_game *game, char target)
{
	if (target == 'C')
	{
		game->collectibles--;
		if (game->collectibles == 0)
			game->map[game->exit_height][game->exit_length] = 'E';
	}
	if (target == 'E' && game->collectibles == 0)
	{
		ft_printf("You win BOOOM!\n");
		free_game(game);
		exit(EXIT_SUCCESS);
	}
	if (target == 'X')
	{
		ft_printf("Game Over! Tu t'es fait attraper par MaxLeVilain.\n");
		free_game(game);
		exit(EXIT_SUCCESS);
	}
}

void	move_player(t_game *game, int new_row, int new_col)
{
	char	target;

	if (new_row < 0 || new_row >= game->height || new_col < 0
		|| new_col >= game->length)
		return ;
	target = game->map[new_row][new_col];
	if (!can_move(target))
		return ;
	game->map[game->player_height][game->player_length] = '0';
	game->player_height = new_row;
	game->player_length = new_col;
	game->map[new_row][new_col] = 'P';
	game->moves_count++;
	ft_printf("Moves: %d\n", game->moves_count);
	handle_special_cases(game, target);
	render_map(game);
}
