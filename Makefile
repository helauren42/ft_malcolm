NAME     = ft_malcolm

CC       = cc
CFLAGS   = -Wall -Wextra -Werror
CPPFLAGS = -Iinc -I$(LIBFT_DIR) -MMD -MP

LIBFT_DIR = libft
LIBFT     = $(LIBFT_DIR)/libft.a

SRC_DIR  = src
OBJ_DIR  = build

SRCS     = $(wildcard $(SRC_DIR)/*.c)
OBJS     = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS     = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -o $@

$(LIBFT): FORCE
	$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(LIBFT)

re: fclean all

compile_commands.json:
	$(MAKE) fclean
	bear -- $(MAKE) -k all

.PHONY: all clean fclean re compile_commands.json FORCE

FORCE:

-include $(DEPS)
