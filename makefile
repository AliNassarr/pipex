# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/09 23:30:18 by alnassar          #+#    #+#              #
#    Updated: 2025/08/10 00:30:45 by alnassar         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

/* ============= Makefile ============= */
NAME = pipex
CC = gcc
CFLAGS = -Wall -Wextra -Werror
SRCS = main.c utils.c path.c ft_split.c error.c helper.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c pipex.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re