# Compiler settings
CC = g++
CFLAGS = -Wall -std=gnu++11 -g  # <--- ADD -g HERE
INCLUDE = -I../include

# Directory structure
SRC_DIR = src

# Object files
# OBJS = lex.yy.o parser.tab.o semantics.o symTable.o quads.o # Not strictly used by make for dependencies here, but good for reference

# Target executable
TARGET = my_parser

# Default target - just build the parser
all: $(TARGET)

# Build the parser
# It's generally better to have separate rules for object files
# to avoid recompiling everything if only one .cpp file changes.
# However, for simplicity and to ensure -g is applied, let's keep your structure for now.
$(TARGET): $(SRC_DIR)/scanner.l $(SRC_DIR)/parser.y \
            $(SRC_DIR)/semantics.cpp $(SRC_DIR)/symTable.cpp $(SRC_DIR)/quads.cpp
	cd $(SRC_DIR) && \
	echo "Running flex..." && \
	flex scanner.l && \
	echo "Running bison..." && \
	bison -d -o parser.tab.cpp parser.y && \
	echo "Compiling lex.yy.c..." && \
	$(CC) $(CFLAGS) -c lex.yy.c       -o lex.yy.o    $(INCLUDE) && \
	echo "Compiling parser.tab.cpp..." && \
	$(CC) $(CFLAGS) -c parser.tab.cpp -o parser.tab.o $(INCLUDE) && \
	echo "Compiling semantics.cpp..." && \
	$(CC) $(CFLAGS) -c semantics.cpp  -o semantics.o  $(INCLUDE) && \
	echo "Compiling symTable.cpp..." && \
	$(CC) $(CFLAGS) -c symTable.cpp   -o symTable.o   $(INCLUDE) && \
	echo "Compiling quads.cpp..." && \
	$(CC) $(CFLAGS) -c quads.cpp      -o quads.o      $(INCLUDE) && \
	echo "Linking $(TARGET)..." && \
	$(CC) $(CFLAGS) -o $(TARGET) lex.yy.o parser.tab.o \
	          semantics.o symTable.o quads.o $(INCLUDE) && \
	echo "Moving $(TARGET) to parent directory..." && \
	mv $(TARGET) .. && \
	echo "Build complete."

# Test a specific file - usage: make test FILE=path/to/your/test.asc
test: $(TARGET)
	./$(TARGET) $(FILE)

# Run the parser with no arguments
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	cd $(SRC_DIR) && rm -f lex.yy.c parser.tab.cpp parser.tab.hpp *.o
	rm -f $(TARGET) quads.txt # Also clean quads.txt if it's an output

.PHONY: all clean test run