NAME = myworld_tests
CC = gcc
CFLAGS = -Wall -Wextra -I../include --coverage
LDFLAGS = -lcriterion

SRCS = \
	common/command.c \
	test_mandatory_runtime.c \
	test_projection_texture_selection.c \
	test_toolbar_effects.c \
	test_editor_contracts.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
