# Define variables
CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = push_swap

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

SRC_DIR = src
SRC =	$(SRC_DIR)/main.c \
		$(SRC_DIR)/parse.c \
		$(SRC_DIR)/parse_utils.c \
		$(SRC_DIR)/stack_init.c \
		$(SRC_DIR)/stack_utils.c \
		$(SRC_DIR)/swap.c \
		$(SRC_DIR)/push.c \
		$(SRC_DIR)/rotate.c \
		$(SRC_DIR)/reverse_rotate.c \
		$(SRC_DIR)/sort_small.c \
		$(SRC_DIR)/sort_big.c \
		$(SRC_DIR)/index.c \
		$(SRC_DIR)/target.c \
		$(SRC_DIR)/cost.c \
		$(SRC_DIR)/move.c \
		$(SRC_DIR)/free.c

OBJ = $(SRC:.c=.o)

INCLUDES = -I includes -I $(LIBFT_DIR)

# Targets
all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJ)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
