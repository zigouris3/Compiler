# MAKE FILE STILL NOT WORKING SO TO RUN: 
go to /src 
rm *.o 
flex scanner.l 
bison -d -o parser.tab.cpp parser.y
g++ -Wall -std=gnu++11 -c lex.yy.c -o lex.yy.o -I../include 
g++ -Wall -std=gnu++11 -c parser.tab.cpp -o parser.tab.o -I../include
g++ -Wall -std=gnu++11 -c semantics.cpp -o semantics.o -I../include
g++ -Wall -std=gnu++11 -c symTable.cpp -o symTable.o -I../include
g++ -o my_parser lex.yy.o parser.tab.o semantics.o symTable.o -I../include
./my_parser test.alpha

./my_parser ../phase2_tests/Working/Anonymous.asc
./my_parser ../phase2_tests/Working/Block.asc
./my_parser ../phase2_tests/Working/Circle.asc
./my_parser ../phase2_tests/Working/GlobalAndLocal.asc
./my_parser ../phase2_tests/Working/Grammar.asc
./my_parser ../phase2_tests/Working/Random.asc
./my_parser ../phase2_tests/Working/ShadowedNameOffunctions.asc
./my_parser ../phase2_tests/Working/Simple.asc
./my_parser ../phase2_tests/Working/Tree.asc

./my_parser ../phase2_tests/Errors/Error0.asc
./my_parser ../phase2_tests/Errors/Error1.asc
./my_parser ../phase2_tests/Errors/Error2.asc
./my_parser ../phase2_tests/Errors/Error3.asc
./my_parser ../phase2_tests/Errors/Error4.asc
./my_parser ../phase2_tests/Errors/Error5.asc
./my_parser ../phase2_tests/Errors/Error6.asc
./my_parser ../phase2_tests/Errors/Error7.asc
./my_parser ../phase2_tests/Errors/Error8.asc
./my_parser ../phase2_tests/Errors/Error9.asc
./my_parser ../phase2_tests/Errors/Error10.asc
./my_parser ../phase2_tests/Errors/Error11.asc
./my_parser ../phase2_tests/Errors/Error12.asc
# Alpha Language Parser - Phase 2

This README explains how to integrate and use the semantic analyzer for the Alpha language.

## Files Overview

1. **parser.y** - The Bison parser file implementing the grammar rules and semantic actions
2. **symTable.h/cpp** - Symbol table implementation for tracking variables and functions
3. **semantics.h/cpp** - Semantic analysis functions for handling identifiers, functions, etc.
4. **lexer_adapter.cpp** - Adapter to connect your Phase 1 lexer with the Bison parser
5. **Makefile** - Build instructions for compiling the project

## Integration Steps

### 1. Fix include paths

Make sure the include path in symTable.cpp uses forward slashes:
```cpp
// Change this:
#include "include\symTable.h"

// To this:
#include "symTable.h"
```

### 2. Compile and link

Run the provided Makefile:
```bash
make
```

This will:
- Compile all C++ files (symTable.cpp, semantics.cpp, lexer_adapter.cpp)
- Generate parser files with Bison
- Link everything together into an executable called "alpha"

### 3. Run a test

```bash
make test
```

Or manually:
```bash
./alpha test.alpha
```

## How It Works

The integration works as follows:

1. Your **Phase 1 lexer** (using alpha_yylex) produces tokens
2. The **lexer_adapter.cpp** converts these tokens to the format expected by Bison
3. The **parser.y** uses these tokens to build a parse tree
4. While parsing, **semantic actions** call functions in semantics.cpp
5. These actions build and maintain a **symbol table**, tracking variables and functions
6. The parser produces syntax/semantic errors when rules are violated
7. At the end, it prints the final symbol table

## Common Issues

1. **"Semantic value used inside actions but has not declared the type"**
   - Make sure all non-terminals with semantic values have `%type` declarations

2. **Token mapping errors**
   - Check that the token names in lexer_adapter.cpp match your actual token names

3. **Include path errors**
   - Verify paths use forward slashes and files are in the expected locations

4. **Symbol table inconsistencies**
   - Use the `.print()` method to debug the symbol table state at various points

## Expanding the Implementation

To add more semantic checks:
1. Add new helper functions in semantics.cpp
2. Call them from appropriate actions in parser.y
3. Handle errors appropriately with YYERROR or error messages

## Assignment Requirements

This implementation fulfills the requirements:
- Prints grammar rules as they're reduced
- Maintains a symbol table for variables and functions
-