# --- config ---
NAME     = fixed_2
CXX      = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
LDFLAGS  = -lm

SRC = main.cpp Fixed.cpp
OBJ = $(SRC:.cpp=.o)
DEPS = Fixed.hpp

# --- rules ---
all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) $(LDFLAGS) -o $(NAME)

%.o: %.cpp $(DEPS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
