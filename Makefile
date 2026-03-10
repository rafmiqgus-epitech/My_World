NAME = my_world
CC = epiclang
CFLAGS = -Wall -Wextra -Iinclude -g3 $(shell pkg-config --cflags csfml-graphics csfml-window csfml-system csfml-audio)
LDFLAGS = -L./lib -lmy $(shell pkg-config --libs csfml-graphics csfml-window csfml-system csfml-audio) -lm

SRCS_DIR = src
SRCS = $(SRCS_DIR)/main.c \
	   $(SRCS_DIR)/app/app.c \
	   $(SRCS_DIR)/app/lifecycle.c \
	   $(SRCS_DIR)/render/window.c \
	   $(SRCS_DIR)/render/tiles.c \
	   $(SRCS_DIR)/render/render.c \
	   $(SRCS_DIR)/render/buttons.c \
	   $(SRCS_DIR)/render/assets.c \
	   $(SRCS_DIR)/render/textures.c \
	   $(SRCS_DIR)/projection/isometric.c \
	   $(SRCS_DIR)/map/map.c \
	   $(SRCS_DIR)/map/grid.c \
	   $(SRCS_DIR)/input/events.c \
	   $(SRCS_DIR)/input/keyboard.c \
	   $(SRCS_DIR)/input/mouse.c \
	   $(SRCS_DIR)/tools/selection.c \

BUILD_DIR = build
OBJS_DIR = $(BUILD_DIR)/obj
DEPS_DIR = $(BUILD_DIR)/dep
BIN_DIR = $(BUILD_DIR)/bin
TARGET = $(BIN_DIR)/$(NAME)
OBJS = $(SRCS:$(SRCS_DIR)/%.c=$(OBJS_DIR)/%.o)
DEPS = $(SRCS:$(SRCS_DIR)/%.c=$(DEPS_DIR)/%.d)

LIB_DIR = lib/my
LIB = libmy.a

all: $(NAME)

$(NAME): $(TARGET)
	ln -sf $(TARGET) $(NAME)

$(TARGET): $(LIB) $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) -o $(TARGET) $(OBJS) $(LDFLAGS)

$(LIB):
	$(MAKE) -C $(LIB_DIR)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c include/*.h
	@mkdir -p $(dir $@)
	@mkdir -p $(dir $(DEPS_DIR)/$*.d)
	$(CC) $(CFLAGS) -MMD -MP -MF $(DEPS_DIR)/$*.d -MT $@ -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
	$(MAKE) -C $(LIB_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

tests_run: all
	$(MAKE) -C tests re
	./tests/myworld_tests

compdb:
	@mkdir -p $(BUILD_DIR)
	bear --output $(BUILD_DIR)/compile_commands.json -- $(MAKE) -B $(OBJS)

recompdb: fclean compdb all

-include $(DEPS)

.PHONY: all clean fclean re tests_run compdb recompdb
