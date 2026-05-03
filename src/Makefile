NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude
LIBFT = libft/libft.a

# List all your source files here
SRCS = src/main.c src/parsing.c src/operations_swap_push.c src/operations_rotate.c \
       src/sort_small.c src/sort_big.c src/utils.c
OBJS = $(SRCS:.c=.o)

all: $(LIBFT) $(NAME)

# Compile libft
$(LIBFT):
	make -C libft

# Link everything together
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

clean:
	make clean -C libft
	rm -f $(OBJS)

fclean: clean
	make fclean -C libft
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
