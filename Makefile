NAME        = philo
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -pthread -g
INCLUDES    = -I.

SRCS =	main.c \
		parse.c \
		init.c \
		start.c \
		routine.c \
		monitor.c \
		print.c \
		time.c \
		cleanup.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
