NAME = philo

CC = cc

CFLAGS = -Wall -Werror -Wextra -g

Y = "\033[33m \033[1m"
R = "\033[31m \033[1m"
G = "\033[32m \033[1m"
B = "\033[34m \033[1m"
X = "\033[0m"
UP = "\033[A \033[1m"
CUT = "\033[K \033[1m"

CFILES = src/main.c src/control.c src/eat_and_die_check.c src/init.c src/mutex_utils.c \
		src/set_table.c src/routine.c src/time.c src/utils.c src/thread.c \
		src/free_func.c src/print_message.c

OBJECTS = $(CFILES:.c=.o)

all: $(NAME)

%.o : %.c
	@echo $(Y) Philosophers Compiling [$<]...$(Y)
	@$(CC) $(CFLAGS) -c -o $@ $<
	@printf $(UP)$(CUT)

$(NAME): $(OBJECTS)

	@printf $(UP)$(CUT)
	@printf "                                               \r"
	@echo "██████╗ ██╗  ██╗██╗██╗      ██████╗ ███████╗ ██████╗ ██████╗ ██╗  ██╗███████╗██████╗ ███████╗"
	@echo "██╔══██╗██║  ██║██║██║     ██╔═══██╗██╔════╝██╔═══██╗██╔══██╗██║  ██║██╔════╝██╔══██╗██╔════╝"
	@echo "██████╔╝███████║██║██║     ██║   ██║███████╗██║   ██║██████╔╝███████║█████╗  ██████╔╝███████╗"
	@echo "██╔═══╝ ██╔══██║██║██║     ██║   ██║╚════██║██║   ██║██╔═══╝ ██╔══██║██╔══╝  ██╔══██╗╚════██║"
	@echo "██║     ██║  ██║██║███████╗╚██████╔╝███████║╚██████╔╝██║     ██║  ██║███████╗██║  ██║███████║"
	@echo "╚═╝     ╚═╝  ╚═╝╚═╝╚══════╝ ╚═════╝ ╚══════╝ ╚═════╝ ╚═╝     ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝╚══════╝"
	@echo "    \033[34m                       \033[1mBY:  osarikay\033[0m"
	@$(CC) $(CFLAGS) $(OBJECTS) -o $(NAME)

clean:
	@rm -f $(OBJECTS)
	@echo $(R)Removed [$(OBJECTS)]$(X)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re