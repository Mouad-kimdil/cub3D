# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mkimdil <mkimdil@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/26 21:34:17 by hel-asli          #+#    #+#              #
#    Updated: 2024/12/31 18:54:32 by mkimdil          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = cc
CFLAGS =  -Wall -Wextra -Werror -Wunreachable-code -Ofast #-fsanitize=address -g
SRCS = cub3D.c utils/err_utils.c utils/str_utils.c get_next_line/get_next_line.c \
	get_next_line/get_next_line_utils.c utils/ft_split.c utils/ft_splitv2.c \
	parsing/parsing_utils.c parsing/parsing_utils2.c utils/mem_utils.c utils/arr_utils.c \
	parsing/parse_map.c

RM = rm -rf
NPROC = $(shell nproc)
HEADER = cub3D.h
MLX_LIB = MLX42/build/libmlx42.a
OS = $(shell uname -s)


ifeq ($(OS), Linux)
	ifeq ($(USER), hel-asli)
		LINK = -lglfw -ldl -pthread -lm -L/goinfre/hel-asli/glfw/lib
	endif
	ifeq ($(USER), mkimdil)
		LINK = -lglfw -ldl -pthread -lm -L/goinfre/$(USER)/lib
	else
		LINK = -IMLX42/include -ldl -lglfw -pthread -lm
	endif
else
	LINK = -lglfw -ldl -L/Users/$(USER)/.brew/opt/glfw/lib
endif

OBJS = $(addprefix obj/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_LIB) $(LINK) -o $@

$(MLX_LIB):
	@cmake -S MLX42 -B MLX42/build
	@make -C MLX42/build -j$(NPROC)

obj/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) obj

fclean: clean
	$(RM) $(NAME)
	$(RM) $(MLX_LIB) MLX42/build

re: fclean all

