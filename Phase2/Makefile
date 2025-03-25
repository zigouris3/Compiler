CC = g++                  # Compiler
CFLAGS = -Wall -std=c++11  # Compiler flags
LDFLAGS = -L"C:/MinGW/msys/1.0/lib" -lfl  # Linker flags for Flex

# Directories
INC_DIR = ./include
SRC_DIR = ./src

# Files
SRCS = $(SRC_DIR)/symTable.cpp $(SRC_DIR)/semantics.cpp  # C++ source files
OBJS = $(SRCS:.cpp=.o) $(SRC_DIR)/parser.o          # Object files
TARGET = alpha

# Lexer and parser sources
LEX_SRC = $(SRC_DIR)/scanner.l
YACC_SRC = $(SRC_DIR)/parser.y

# Generated files
LEX_C = $(SRC_DIR)/lex.yy.c
YACC_C = $(SRC_DIR)/parser.c
YACC_H = $(SRC_DIR)/parser.h

all: $(TARGET)

# Link all object files to create the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Generate lex.yy.c from scanner.l
$(LEX_C): $(LEX_SRC)
	cd $(SRC_DIR) && flex $(notdir $(LEX_SRC))

# Generate parser.c and parser.h from parser.y
$(YACC_C) $(YACC_H): $(YACC_SRC)
	cd $(SRC_DIR) && bison -d -v $(notdir $(YACC_SRC)) -o parser.c

# Compile parser.c to parser.o
$(SRC_DIR)/parser.o: $(YACC_C)
	$(CC) $(CFLAGS) -c $< -o $@ -I$(INC_DIR)

# Compile C++ source files
$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp $(YACC_H)
	$(CC) $(CFLAGS) -c $< -o $@ -I$(INC_DIR)

# Clean up
clean:
	rm -f $(TARGET) $(OBJS) $(YACC_C) $(YACC_H) $(SRC_DIR)/parser.output $(LEX_C)

# Run test
test: $(TARGET)
	./$(TARGET) test.alpha

.PHONY: all clean test
