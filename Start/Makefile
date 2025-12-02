NAME = mini_libx_test
CC = cc
CFLAGS = -Wall -Wextra -Werror
MLX_LIB = minilibx/libmlx.a
MLX_FLAGS = -Lminilibx -lmlx -lXext -lX11 -lm -lz
MLX_LIB_DIR = minilibx/
SRCS = main.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(MLX_LIB):
	@make -C $(MLX_LIB_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -I$(MLX_LIB_DIR) -c $< -o $@

$(NAME): $(OBJS) $(MLX_LIB)
	$(CC) $(OBJS) $(MLX_FLAGS) -o $(NAME)
	@echo ">> mini_libx_test compiled"

clean:
	rm -f $(OBJS)
	@make clean -C $(MLX_LIB_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
