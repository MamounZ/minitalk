LIBFT_L = -L./libft -lft
LIBFT_PATH = ./libft

CC = cc
CCFLAGS = -Wall -Werror -Wextra

SERVER = server
CLIENT = client
SRCS_SERVER = server.c
SRCS_CLIENT = client.c

OBJS_SERVER = $(SRCS_SERVER:.c=.o)
OBJS_CLIENT = $(SRCS_CLIENT:.c=.o)


all:  LIBFT $(SERVER) $(CLIENT) 

$(SERVER) $(CLIENT): $(OBJS_SERVER) $(OBJS_CLIENT) 
		cc $(CCFLAGS) $(OBJS_SERVER) $(LIBFT_L) -o $(SERVER)
		cc $(CCFLAGS) $(OBJS_CLIENT) $(LIBFT_L) -o $(CLIENT)

LIBFT:
		make -C $(LIBFT_PATH)


clean:	
		make clean -C $(LIBFT_PATH)
		rm -rf $(OBJS_SERVER) $(OBJS_CLIENT)

fclean:	clean
		make fclean -C $(LIBFT_PATH)
		rm -rf $(SERVER) $(CLIENT)

re:	fclean all

.PHONY: all clean fclean re
