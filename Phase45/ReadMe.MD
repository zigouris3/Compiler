# Alpha Language Parser - Phase 5
# Authors:<br> csd4631 Dimitris Zygouris <br> csd4592 Giorgos Arvanitis <br> csd3815 Kiriaki Palasidi


## Files Overview

1. **parser.y** - The Bison parser file implementing the grammar rules and semantic actions
2. **symTable.h/cpp** - Symbol table implementation for tracking variables and functions
3. **semantics.h/cpp** - Semantic analysis functions for handling identifiers, functions, etc.
4. **context_tracker.h** - Tracking context of if we are in function or loop to be able to use return, break, continue statements
5. **al.h** - Header file for the lexer, defining tokens and types
6. **quads.h/cpp** - Quad generation for intermediate representation
4. **Makefile** - Build instructions for compiling the project

## Integration Steps


### 1. Run a test


run the vm :
```bash
make exec FILE=[file_path]
e.g. : make exec FILE=phase45_tests/08_arith.asc
```

Or manually:
```bash
./alpha test.alpha
```
<br>
To run without test file input:

```bash
make run
```
<br>
To clean up the test directory:
   
   ```bash
   make clean
   ```


## How It Works


1. Only arithmetic expressions are supported in this phase, some other stuff too not consistently
