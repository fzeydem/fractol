NAME		=	fractol

CC			=	cc
INC_DIR		=	includes
CFLAGS		=	-Wall -Wextra -Werror -I$(INC_DIR)

MANDATORY_DIR	=	src
BONUS_DIR		=	src_bonus

MANDATORY_SRCS	=	$(MANDATORY_DIR)/main.c \
					$(MANDATORY_DIR)/args.c \
					$(MANDATORY_DIR)/graphics.c \
					$(MANDATORY_DIR)/hooks.c \
					$(MANDATORY_DIR)/render.c \
					$(MANDATORY_DIR)/mandelbrot.c \
					$(MANDATORY_DIR)/julia.c \
					$(MANDATORY_DIR)/color.c \
					$(MANDATORY_DIR)/utils_a.c \
					$(MANDATORY_DIR)/utils_b.c \
					$(MANDATORY_DIR)/utils_char.c \
					$(MANDATORY_DIR)/utils_str.c

BONUS_SRCS	=	$(BONUS_DIR)/main_bonus.c \
				$(BONUS_DIR)/args_bonus.c \
				$(BONUS_DIR)/graphics_bonus.c \
				$(BONUS_DIR)/hooks_bonus.c \
				$(BONUS_DIR)/render_bonus.c \
				$(BONUS_DIR)/mandelbrot_bonus.c \
				$(BONUS_DIR)/julia_bonus.c \
				$(BONUS_DIR)/burning_bonus.c \
				$(BONUS_DIR)/color_bonus.c \
				$(BONUS_DIR)/utils_a_bonus.c \
				$(BONUS_DIR)/utils_b_bonus.c \
				$(BONUS_DIR)/utils_char_bonus.c \
				$(BONUS_DIR)/utils_str_bonus.c \
				$(BONUS_DIR)/close_bonus.c

ifeq ($(BONUS),1)
SRCS		=	$(BONUS_SRCS)
OBJ_DIR		=	obj_bonus
else
SRCS		=	$(MANDATORY_SRCS)
OBJ_DIR		=	obj
endif

OBJS		=	$(SRCS:%.c=$(OBJ_DIR)/%.o)

MLX_DIR		?=	lib/minilibx-linux
MLX_INC		=	-I$(MLX_DIR)
MLX_LIB		=	-L$(MLX_DIR)
MLX_FLAGS	=	-lmlx -lXext -lX11 -lm

all:		$(NAME)

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_INC) $(MLX_LIB) $(MLX_FLAGS) -o $@

$(OBJ_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(MLX_INC) -c $< -o $@

clean:
	rm -rf obj obj_bonus

fclean:	clean
	rm -f $(NAME)

re:		fclean all

bonus:
	$(MAKE) BONUS=1 all

.PHONY:	all clean fclean re bonus
