##
## EPITECH PROJECT, 2024
## Gomoku
## File description:
## Makefile
##

NAME	= pbrain-gomoku-ai

SRC		= src/main.cpp \
		  src/Board.cpp \
		  src/AI.cpp \
		  src/Protocol.cpp \
		  src/Pattern.cpp \
		  src/Threat.cpp \
		  src/ThreatSpaceSearch.cpp

OBJ		= $(SRC:.cpp=.o)

CXX		= g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -O3 -I./include

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) -o $(NAME) $(CXXFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
