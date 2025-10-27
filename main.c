/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 16:40:00 by doaamabr          #+#    #+#             */
/*   Updated: 2025/10/23 20:04:55 by doaamabr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	init_and_validate(t_game *game, char **argv)
{
	if (parse_return(argv[1], game))
	{
		if (game->map)
			free_map(game->map);
		return (1);
	}
	set_player_position(game, game->map);
	if (!validate_game_data(game))
	{
		free_map(game->map);
		ft_printf("Error: Invalid map data\n");
		return (1);
	}
	return (0);
}

static int	setup_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		free_map(game->map);
		ft_printf("Error: mlx init failed\n");
		return (1);
	}
	if (load_textures(game))
		return (1);
	game->window = mlx_new_window(game->mlx, game->length * WIDTH, game->height
			* HEIGHT, "so_long");
	if (!game->window)
		return (1);
	render_map(game);
	mlx_hook(game->window, CROSS, 0, close_window, game);
	mlx_key_hook(game->window, key_hook, game);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_printf("Usage: ./so_long map.ber\n");
		return (1);
	}
	init_game_data(&game); 
	if (init_and_validate(&game, argv) || setup_mlx(&game))
		return (1);
	mlx_loop(game.mlx);
	free_game(&game);
	return (0);
}
