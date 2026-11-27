NAME		= codexion
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
SRCS		= main.c parse.c init.c init_utils.c init_alloc.c \
			heap.c heap_ops.c dongle.c dongle_wait.c \
			coder.c coder_sync.c coder_pair.c log.c burnout.c monitor.c
OBJS		= $(SRCS:.c=.o)
HEADER		= codexion.h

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
