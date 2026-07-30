COMPILER = c++
FLAGS = -std=c++98 -Wall -Wextra -Werror 
NAME = webserv

SRC = \
	main.cpp \
	src/config/CommentRemover.cpp \
	src/config/Parsing.cpp \
	src/config/SyntaxError.cpp \
	src/config/Token.cpp \
	src/config/Tokenizer.cpp \
	src/Server.cpp \
	src/ServerHost.cpp \
	src/utils/utils.cpp \
	src/utils/url_parser_utils.cpp \
	src/config/ServerHostFactory.cpp \
	src/LocationConfig.cpp \
	src/CgiConfig.cpp \
	http_handle/Request_parse.cpp \
	http_handle/Request.cpp \
	http_handle/response_status.cpp \
	http_handle/routing_path.cpp \
	http_handle/methods_handle.cpp \
	http_handle/Response.cpp \
	http_handle/utils.cpp \
	http_handle/Cgi_handler.cpp \

HEADERS = \
	src/CgiConfig.hpp \
	src/config/CommentRemover.hpp \
	src/config/Parsing.hpp \
	src/config/ServerHostFactory.hpp \
	src/config/SyntaxError.hpp \
	src/config/Token.hpp \
	src/config/Tokenizer.hpp \
	src/LocationConfig.hpp \
	src/ServerHost.hpp \
	src/Server.hpp \
	src/utils/utils.hpp \
	src/LocationConfig.hpp \
	src/CgiConfig.hpp \
	http_handle/Cgi_handler.hpp 

OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@mkdir  -p /tmp/webserv42
	$(COMPILER) $(FLAGS) -o $(NAME) $(OBJ)

%.o: %.cpp $(HEADERS)
	$(COMPILER) $(FLAGS) -c $< -o $@

re: fclean all

clean:
	@rm -rf $(OBJ)
	@echo "Cleaned the object files."

fclean: clean
	@rm -rf $(NAME)
	@echo "Cleaned the executable file."
