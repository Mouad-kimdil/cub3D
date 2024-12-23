NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = cub3D.c libc.c
RM = rm -rf
NPROC = $(shell nproc)
HEADER = cub3D.h
MLX_LIB = MLX42/build/libmlx42.a
OS = $(shell uname -s)

ifeq ($(OS), Linux)
	ifeq ($(USER), hel-asli)
		LINK = -lglfw -ldl -L/goinfre/hel-asli/glfw/lib
	endif
	ifeq ($(USER), mkimdil)
		LINK = -lglfw -ldl -L/goinfre/$(USER)/lib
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
