# Compiler settings
CC = g++
CFLAGS = -Wall -std=gnu++11 -g
INCLUDE = -I../include

# Warning suppression for generated code
FLEX_FLAGS = -Wno-unused-label -Wno-unused-function
BISON_FLAGS = -Wno-unused-function

# Directory structure
SRC_DIR = src
VM_DIR = vm

# Target executables
COMPILER = alpha_compiler
VM = alpha_vm

DUMP_BINARY = dump_binary

# Add new target
$(DUMP_BINARY): $(SRC_DIR)/dump_binary.cpp
	$(CC) $(CFLAGS) -o $(DUMP_BINARY) $(SRC_DIR)/dump_binary.cpp $(INCLUDE)


# Default target - build both compiler and VM
all: $(COMPILER) $(VM) $(DUMP_BINARY)

# Build the compiler with target code generation
$(COMPILER): $(SRC_DIR)/scanner.l $(SRC_DIR)/parser.y \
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
	$(CC) $(CFLAGS) -o $(COMPILER) lex.yy.o parser.tab.o \
	          semantics.o symTable.o quads.o target_code.o $(INCLUDE) && \
	mv $(COMPILER) ..

# Build the VM - CORRECTED FOR ACTUAL FILES PROVIDED
$(VM): $(VM_DIR)/main.cpp $(VM_DIR)/avm.cpp
	$(CC) $(CFLAGS) -o $(VM) \
	    $(VM_DIR)/main.cpp \
	    $(VM_DIR)/avm.cpp \
	    -I$(VM_DIR) -Iinclude

# Compile and run - usage: make exec FILE=path/to/your/test.asc
exec: $(COMPILER) $(VM)
	@echo "=== Compiling $(FILE) ==="
	./$(COMPILER) $(FILE)
	@if [ -f alpha.abc ]; then \
		echo "=== Running VM ==="; \
		./$(VM) alpha.abc; \
	else \
		echo "Compilation failed - no bytecode generated"; \
		exit 1; \
	fi

# Just compile - usage: make compile FILE=path/to/your/test.asc
compile: $(COMPILER)
	./$(COMPILER) $(FILE)

# Just run VM - usage: make vm FILE=alpha.abc
vm: $(VM)
	./$(VM) $(FILE)


dump: $(DUMP_BINARY)
	./$(DUMP_BINARY) $(FILE)
# Test a specific file - usage: make test FILE=path/to/your/test.asc
test: compile

# Run the compiler with no arguments
run-compiler: $(COMPILER)
	./$(COMPILER)

# Run the VM with no arguments (shows usage)
run-vm: $(VM)
	./$(VM)

# Clean up
clean:
	cd $(SRC_DIR) && rm -f lex.yy.c parser.tab.cpp parser.tab.hpp *.o
	rm -f $(COMPILER) $(VM) $(DUMP_BINARY) quads.txt target.txt alpha.abc
# Additional targets for debugging
debug-quads: $(COMPILER)
	./$(COMPILER) $(FILE)
	@if [ -f quads.txt ]; then \
		echo "=== Intermediate Code (Quads) ==="; \
		cat quads.txt; \
	fi

debug-target: $(COMPILER)
	./$(COMPILER) $(FILE)
	@if [ -f target.txt ]; then \
		echo "=== Target Code ==="; \
		cat target.txt; \
	fi

debug-binary: $(COMPILER)
	./$(COMPILER) $(FILE)
	@if [ -f alpha.abc ]; then \
		echo "=== Binary File (hexdump) ==="; \
		hexdump -C alpha.abc | head -50; \
	fi

debug-all: $(COMPILER)
	./$(COMPILER) $(FILE)
	@if [ -f quads.txt ]; then \
		echo "=== Intermediate Code (Quads) ==="; \
		cat quads.txt; \
		echo ""; \
	fi
	@if [ -f target.txt ]; then \
		echo "=== Target Code ==="; \
		cat target.txt; \
		echo ""; \
	fi
	@if [ -f alpha.abc ]; then \
		echo "=== Binary File Size ==="; \
		ls -la alpha.abc; \
	fi

# Full pipeline debug - compile and run with verbose output
debug-exec: $(COMPILER) $(VM)
	@echo "=== Compiling $(FILE) ==="
	./$(COMPILER) $(FILE)
	@if [ -f quads.txt ]; then \
		echo "\n=== Intermediate Code (Quads) ==="; \
		cat quads.txt; \
	fi
	@if [ -f target.txt ]; then \
		echo "\n=== Target Code ==="; \
		cat target.txt; \
	fi
	@if [ -f alpha.abc ]; then \
		echo "\n=== Running VM ==="; \
		./$(VM) alpha.abc; \
	else \
		echo "Compilation failed - no bytecode generated"; \
		exit 1; \
	fi

# Create VM directory structure
setup-vm:
	mkdir -p $(VM_DIR)
	@echo "VM directory created. Add your VM source files to $(VM_DIR)/"

.PHONY: all clean test compile exec vm run-compiler run-vm \
        debug-quads debug-target debug-binary debug-all debug-exec setup-vm