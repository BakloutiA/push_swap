NAME        = push_swap
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -Iinclude

SRC_DIR     = src/
OBJ_DIR     = obj/

SRCS        = main.c \
              parsing.c \
              utils.c \
              operations_swap_push.c \
              operations_rotate.c \
              sort_small.c \
              sort_big.c

OBJ         = $(addprefix $(OBJ_DIR), $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
