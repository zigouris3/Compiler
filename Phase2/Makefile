CC = g++
CFLAGS = -Wall -std=c++11
LDFLAGS = -lfl

# Directories
INC_DIR = ./include
SRC_DIR = ./src

# Files
SRCS = $(SRC_DIR)/symTable.cpp $(SRC_DIR)/semantics.cpp $(SRC_DIR)/lexer_adapter.cpp
OBJS = $(SRCS:.cpp=.o) $(SRC_DIR)/parser.tab.o
TARGET = alpha

# Lexer and parser sources
LEX_SRC = $(SRC_DIR)/scanner.l
YACC_SRC = $(SRC_DIR)/parser.y

# Generated files
LEX_C = $(SRC_DIR)/lex.yy.c
YACC_C = $(SRC_DIR)/parser.tab.c
YACC_H = $(SRC_DIR)/parser.tab.h

all: $(TARGET)

# Link all object files to create the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Create parser.tab.c and parser.tab.h from parser.y
$(YACC_C) $(YACC_H): $(YACC_SRC)
	cd $(SRC_DIR) && bison -d -v $(notdir $(YACC_SRC))

# Compile parser.tab.c to parser.tab.o
$(SRC_DIR)/parser.tab.o: $(YACC_C)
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