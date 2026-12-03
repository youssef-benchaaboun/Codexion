NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRC =	src/main.c \
		src/parse.c \
		src/priority_queue.c \
		src/heap.c \
		src/time.c \
		src/init.c \
		src/coder.c \
		src/coder_state.c \
		src/dongle.c \
		src/dongle_pair.c \
		src/monitor.c \
		src/logger.c \
		src/simulation.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c include/codexion.h
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
