NAME		=	push_swap

CC		=	cc
CFLAGS		=	-Wall -Wextra -Werror

# ─── Sources ────────────────────────────────────────────────────────────────
# À compléter avec tes fichiers source
SRCS		=	

OBJS		=	$(SRCS:.c=.o)

# ─── Libft ──────────────────────────────────────────────────────────────────
LIBFT_DIR	=	libft
LIBFT		=	$(LIBFT_DIR)/libft.a

# ─── Includes ───────────────────────────────────────────────────────────────
INCLUDES	=	-I. -I$(LIBFT_DIR)

# ─── Rules ──────────────────────────────────────────────────────────────────
all:		$(NAME)

$(NAME):	$(LIBFT) $(OBJS)
		$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -o $(NAME)

$(LIBFT):
		$(MAKE) -C $(LIBFT_DIR)

%.o:		%.c
		$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
		$(MAKE) -C $(LIBFT_DIR) clean
		rm -f $(OBJS)

fclean:		clean
		$(MAKE) -C $(LIBFT_DIR) fclean
		rm -f $(NAME)

re:		fclean all

.PHONY:		all clean fclean re
