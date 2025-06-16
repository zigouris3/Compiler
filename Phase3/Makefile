# Compiler settings
CC = g++
CFLAGS = -Wall -std=gnu++11 -g
INCLUDE = -I../include

# Warning suppression for generated code
FLEX_FLAGS = -Wno-unused-label -Wno-unused-function
BISON_FLAGS = -Wno-unused-function

# Directory structure
SRC_DIR = src

# Target executable
TARGET = my_parser

# Default target - just build the parser
all: $(TARGET)

# Build the parser with target code generation
$(TARGET): $(SRC_DIR)/scanner.l $(SRC_DIR)/parser.y \
            $(SRC_DIR)/semantics.cpp $(SRC_DIR)/symTable.cpp \
            $(SRC_DIR)/quads.cpp $(SRC_DIR)/target_code.cpp
	cd $(SRC_DIR) && \
	flex scanner.l && \
	bison -d -o parser.tab.cpp parser.y && \
	$(CC) $(CFLAGS) $(FLEX_FLAGS) -c lex.yy.c -o lex.yy.o $(INCLUDE) && \
	$(CC) $(CFLAGS) $(BISON_FLAGS) -c parser.tab.cpp -o parser.tab.o $(INCLUDE) && \
	$(CC) $(CFLAGS) -c semantics.cpp -o semantics.o $(INCLUDE) && \
	$(CC) $(CFLAGS) -c symTable.cpp -o symTable.o $(INCLUDE) && \
	$(CC) $(CFLAGS) -c quads.cpp -o quads.o $(INCLUDE) && \
	$(CC) $(CFLAGS) -c target_code.cpp -o target_code.o $(INCLUDE) && \
	$(CC) $(CFLAGS) -o $(TARGET) lex.yy.o parser.tab.o \
	          semantics.o symTable.o quads.o target_code.o $(INCLUDE) && \
	mv $(TARGET) ..

# Test a specific file - usage: make test FILE=path/to/your/test.asc
test: $(TARGET)
	./$(TARGET) $(FILE)

# Run the parser with no arguments
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	cd $(SRC_DIR) && rm -f lex.yy.c parser.tab.cpp parser.tab.hpp *.o
	rm -f $(TARGET) quads.txt target.txt alpha.abc

# Additional targets for debugging
debug-quads: $(TARGET)
	./$(TARGET) $(FILE)
	@if [ -f quads.txt ]; then \
		echo "=== Intermediate Code (Quads) ==="; \
		cat quads.txt; \
	fi

debug-target: $(TARGET)
	./$(TARGET) $(FILE)
	@if [ -f target.txt ]; then \
		echo "=== Target Code ==="; \
		cat target.txt; \
	fi

debug-all: $(TARGET)
	./$(TARGET) $(FILE)
	@if [ -f quads.txt ]; then \
		echo "=== Intermediate Code (Quads) ==="; \
		cat quads.txt; \
		echo ""; \
	fi
	@if [ -f target.txt ]; then \
		echo "=== Target Code ==="; \
		cat target.txt; \
	fi

.PHONY: all clean test run debug-quads debug-target debug-all