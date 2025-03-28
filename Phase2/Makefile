CC = g++
CFLAGS = -Wall -std=gnu++11
INCLUDE = -I../include

# Target executable name
TARGET = my_parser

# Object files
OBJS = lex.yy.o parser.tab.o semantics.o symTable.o

# Default target
all: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(INCLUDE)

# Generate parser.tab.cpp and parser.tab.hpp from parser.y
parser.tab.cpp parser.tab.hpp: parser.y
	bison -d -o parser.tab.cpp $<

# Generate lex.yy.c from scanner.l
lex.yy.c: scanner.l
	flex $<

# Compile lex.yy.c
lex.yy.o: lex.yy.c parser.tab.hpp
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)

# Compile parser.tab.cpp
parser.tab.o: parser.tab.cpp
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)

# Compile semantics.cpp
semantics.o: semantics.cpp
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)

# Compile symTable.cpp
symTable.o: symTable.cpp
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)

# Run the compiler with a test file
test: $(TARGET)
	./$(TARGET) test.alpha

# Run the compiler with a specific test file
# Usage: make run FILE=your_test_file.alpha
run: $(TARGET)
	./$(TARGET) $(FILE)

# Clean up generated files
clean:
	rm -f *.o lex.yy.c parser.tab.cpp parser.tab.hpp $(TARGET)

# Phony targets
.PHONY: all clean test