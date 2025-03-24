# Compiler and tools
CC = g++
LEX = flex
YACC = bison
CFLAGS = -Wall -std=c++17
SRC = src
OBJ = obj
BIN = bin

# Executable name
EXEC = calcTEST

# All target
all: $(EXEC)

# Linking the final executable
$(EXEC): $(OBJ)/parser.o $(OBJ)/scanner.o
	$(CC) $(CFLAGS) -o $(BIN)/$(EXEC) $(OBJ)/parser.o $(OBJ)/scanner.o

# Generate parser.cpp and parser.hpp with Bison
$(OBJ)/parser.o: $(SRC)/parser.y
	$(YACC) -d -o $(SRC)/parser.cpp $(SRC)/parser.y
	$(CC) $(CFLAGS) -c $(SRC)/parser.cpp -o $(OBJ)/parser.o

# Generate scanner.cpp with Flex
$(OBJ)/scanner.o: $(SRC)/scanner.l
	$(LEX) -o $(SRC)/scanner.cpp $(SRC)/scanner.l
	$(CC) $(CFLAGS) -c $(SRC)/scanner.cpp -o $(OBJ)/scanner.o

# Clean up generated files
clean:
	rm -f $(OBJ)/*.o $(SRC)/scanner.cpp $(SRC)/parser.cpp $(SRC)/parser.hpp $(BIN)/$(EXEC)
	clear
