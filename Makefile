# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hel-asli <hel-asli@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/26 21:34:17 by hel-asli          #+#    #+#              #
#    Updated: 2025/02/24 21:15:48 by hel-asli         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = cc
MANDATORY = mandatory
BONUS = bonus
CFLAGS = -Wall -Wextra -Werror -Wunreachable-code -O3 -fsanitize=address -g -Iincludes

SRCS_MANDATORY = $(MANDATORY)/cub3D.c $(MANDATORY)/utils/err_utils.c $(MANDATORY)/utils/str_utils.c \
		$(MANDATORY)/utils/ft_split.c $(MANDATORY)/utils/ft_splitv2.c $(MANDATORY)/parsing/parsing_utils.c \
		$(MANDATORY)/parsing/parsing_utils2.c $(MANDATORY)/utils/mem_utils.c $(MANDATORY)/utils/arr_utils.c \
		$(MANDATORY)/parsing/parse_map.c $(MANDATORY)/parsing/parsing.c $(MANDATORY)/parsing/color_parse.c \
		$(MANDATORY)/rendering/hooks.c ${MANDATORY}/rendering/raycast.c $(MANDATORY)/rendering/textures.c \
		$(MANDATORY)/parsing/flood_fill.c $(MANDATORY)/utils/raycast_helper.c $(MANDATORY)/utils/str_helper.c \
		$(MANDATORY)/utils/ft_strjoin.c
SRCS_BONUS = $(BONUS)/cub3D_bonus.c $(BONUS)/utils/err_utils.c $(BONUS)/utils/str_utils.c $(BONUS)/utils/ft_split.c $(BONUS)/utils/ft_splitv2.c \
		$(BONUS)/parsing/parsing_utils_bonus.c $(BONUS)/parsing/parsing_utils2_bonus.c $(BONUS)/utils/mem_utils.c ${BONUS}/utils/memory_utils.c \
		${BONUS}/utils/clean_sprites.c ${BONUS}/utils/clean_texture.c ${BONUS}/parsing/parse_map_utils.c ${BONUS}/parsing/flood_fill.c \
		${BONUS}/parsing/flood_fill_utils.c ${BONUS}/utils/settings.c ${BONUS}/utils/update_animation.c ${BONUS}/utils/sprites_utils.c \
		$(BONUS)/utils/arr_utils.c $(BONUS)/parsing/parse_map_bonus.c ${BONUS}/parsing/map_parser_bonus.c $(BONUS)/parsing/parsing_bonus.c \
		$(BONUS)/rendering/hooks.c $(BONUS)/rendering/raycast.c $(BONUS)/rendering/textures.c $(BONUS)/utils/door_lst.c ${BONUS}/utils/sprite_utils2.c \
		$(BONUS)/rendering/sprites.c $(BONUS)/utils/ft_strjoin.c ${BONUS}/utils/generate_path.c ${BONUS}/utils/initialize_sprites.c \
		${BONUS}/utils/load_textures.c ${BONUS}/utils/utils.c ${BONUS}/utils/load_door.c ${BONUS}/utils/load_sprites.c ${BONUS}/utils/sprite_utils3.c \
		${BONUS}/utils/str_utils2.c ${BONUS}/utils/door_utils.c ${BONUS}/utils/raycast_helper.c $(BONUS)/rendering/minimap.c \
	   	$(BONUS)/utils/door_anim.c $(BONUS)/utils/enemy_utils.c $(BONUS)/utils/move_utils.c $(BONUS)/utils/key_events.c \
		$(BONUS)/utils/load_page.c $(BONUS)/utils/minimap_helper.c $(BONUS)/utils/render_utils.c  \
		$(BONUS)/utils/raycast_utils.c $(BONUS)/utils/key_weapon.c $(BONUS)/utils/enemy_helper.c

GNL_SRCS = get_next_line/get_next_line.c get_next_line/get_next_line_utils.c

RM = rm -rf
NPROC = $(shell nproc)
HEADER = includes/cub3D.h
BHEADER = includes/cub3D_bonus.h
MLX_LIB = MLX42/build/libmlx42.a
OS = $(shell uname -s)


ifeq ($(OS), Linux)
	ifeq ($(USER), hel-asli)
		LINK = -lglfw -ldl -pthread -lm -L/goinfre/hel-asli/glfw/lib
	endif
	ifeq ($(USER), mkimdil)
		LINK = -lglfw -ldl -pthread -lm -L/goinfre/$(USER)/lib
	endif
	ifeq ($(USER), cryp70n-13)
		LINK = -lglfw -ldl -pthread -lm -L/usr/local/opt/glfw/lib
	endif
else
	ifeq ($(USER), cryp70n-13)
		LINK = -lglfw -ldl -pthread -lm -L$(shell brew --prefix glfw)/lib
	else
		LINK = -lglfw -ldl -L$(HOME)/.brew/opt/glfw/lib
	endif
endif


OBJS_MANDATORY = $(addprefix obj/, $(SRCS_MANDATORY:.c=.o))
OBJS_BONUS = $(addprefix obj/, $(SRCS_BONUS:.c=.o))
OBJS_GNL = $(addprefix obj/, $(GNL_SRCS:.c=.o))

all: $(NAME)

bonus : $(NAME)_bonus

$(NAME): $(OBJS_MANDATORY) $(OBJS_GNL) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS_MANDATORY) $(OBJS_GNL) $(MLX_LIB) $(LINK) -o $@

$(NAME)_bonus: $(OBJS_BONUS) $(OBJS_GNL) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(OBJS_GNL) $(MLX_LIB) $(LINK) -o $@

$(MLX_LIB):
	@cmake -S MLX42 -B MLX42/build
	@make -C MLX42/build -j$(NPROC)

obj/$(MANDATORY)/%.o: $(MANDATORY)/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

obj/$(BONUS)/%.o: $(BONUS)/%.c $(BHEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

obj/get_next_line/%.o: get_next_line/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) obj

fclean: clean
	$(RM) $(NAME) $(NAME)_bonus

re: fclean all

