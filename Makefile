NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= chunk_sort.c \
			  creat_list.c \
			  initializer.c \
			  main.c \
			  parse_args.c \
			  parse_utils.c \
			  push_operations.c \
			  radix_sort.c \
			  rev_rotate.c \
			  rotate.c \
			  selection_sort.c \
			  sort_small.c \
			  split.c \
			  stack_primitives.c \
			  swap_operations.c \
			  bench.c

OBJS		= $(SRCS:.c=.o)
HEADER		= push_swap.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re