# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: doaamabr <doaamabr@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/18 20:20:25 by doaamabr          #+#    #+#              #
#    Updated: 2025/10/23 19:45:23 by doaamabr         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

MLX_PATH = ./mlx
LIBFT_DIR = libft
PRINTF_DIR = ft_printf
GET_NEXT_LINE_DIR = get_next_line

MLX_LIB = $(MLX_PATH)/libmlx.a
MLX_FLAGS = -L$(MLX_PATH) -lmlx -lXext -lX11 -lm
LIBFT = $(LIBFT_DIR)/libft.a
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a
	
INCLUDES = -I. -I$(MLX_PATH) -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GET_NEXT_LINE_DIR)

SRCS = \
	main.c \
	check.c \
	game_init.c \
	img.c \
	mlx_window.c \
	parsing.c \
	path_validation.c \
	player.c \
	read_map.c \
	utils_map.c \
	afficher.c \
	get_next_line/get_next_line.c \
	get_next_line/get_next_line_utils.c

OBJS = $(SRCS:.c=.o)

GREEN = \033[0;32m
CYAN = \033[0;36m
NC = \033[0m

all: $(NAME)

$(NAME): $(OBJS) $(MLX_LIB) $(LIBFT) $(PRINTF_LIB)
	@echo "🔻💜 Building $(NAME)"
	@$(CC) $(CFLAGS) $(OBJS) $(MLX_LIB) $(LIBFT) $(PRINTF_LIB) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✨ $(NAME) ready!$(NC)"

$(MLX_LIB):
	@echo "🎨 Compiling MiniLibX..."
	@$(MAKE) -C $(MLX_PATH) > /dev/null 2>&1
	@echo "$(GREEN)✅ MiniLibX compiled!$(NC)"

$(LIBFT):
	@echo "📚 Compiling libft..."
	@$(MAKE) -C $(LIBFT_DIR)
	@echo "$(GREEN)✅ Libft compiled!$(NC)"

$(PRINTF_LIB):
	@echo "🖨️  Compiling ft_printf..."
	@$(MAKE) -C $(PRINTF_DIR)
	@echo "$(GREEN)✅ ft_printf compiled!$(NC)"
	
%.o: %.c
	@echo "🦋 Compiling$(GREEN) $<$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(MAKE) -C $(MLX_PATH) clean > /dev/null 2>&1
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(MAKE) -C $(PRINTF_DIR) clean
	@echo "$(CYAN)🧹 Cleaning object files$(NC)"
	@rm -f $(OBJS)

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@$(MAKE) -C $(PRINTF_DIR) fclean
	@echo "$(CYAN)🚮 Cleaning binaries$(NC)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re