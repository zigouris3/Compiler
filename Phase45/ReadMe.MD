# Alpha Language Parser - Phase 3
# Authors:<br> csd4631 Dimitris Zygouris <br> csd4592 Giorgos Arvanitis <br> csd3815 Kiriaki Palasidi

This README explains how to integrate and use the semantic analyzer for the Alpha language.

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

```bash
make test FILE=[file_path]
e.g. : make test FILE=phase3_tests/p3t_basic_expr.asc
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

The integration works as follows:

1. The **Phase 1 lexer** (using alpha_yylex) produces tokens
2. The **parser.y** uses these tokens to build a parse tree
4. While parsing, **semantic actions** call functions in semantics.cpp
5. These actions build and maintain a **symbol table**, tracking variables and functions
6. The parser produces syntax/semantic errors when rules are violated
7. Then we move to the **quad generation** phase, where we create intermediate representation
8. Everything seems to work fine
