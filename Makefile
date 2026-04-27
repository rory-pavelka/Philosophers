NAME = philo

FILES = philo \
		argv_check \
		init \
		thread \
		destroy \
		time \
		routines \
		routines_eat \
		dead_loop \
		monitor \
		print_error \

SRC_DIR = src
OBJ_DIR = .obj
INC_DIR = include

SRCS = $(addprefix $(SRC_DIR)/, $(FILES:%=%.$(FILE_SUFFIX)))
OBJS = $(addprefix $(OBJ_DIR)/, $(FILES:%=%.o))

FILE_SUFFIX = c
COMPILER = cc
FLAGS = -Wall -Wextra -Werror -g -I$(INC_DIR)
RM = rm -rf

all: $(NAME)

$(NAME): $(OBJ_DIR) $(OBJS)
	@echo "Compiling..."
	@$(COMPILER) $(FLAGS) $(OBJS) -o $(NAME)
	@echo "Compilation successful"

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.$(FILE_SUFFIX) | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	@$(COMPILER) $(FLAGS) -c $< -o $@

clean:
	@echo "Cleaning"
	@$(RM) $(OBJS)
	@$(RM) $(OBJ_DIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
