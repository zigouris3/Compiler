### Alpha Language Compiler ###

A complete compiler and virtual machine implementation for the **Alpha** programming language, developed using **Flex**, **Bison (Yacc)**, and **C/C++**.

## Overview

This project implements a multi-phase compiler pipeline that translates Alpha source code into intermediate representation (quads), generates binary target instructions, and executes them on the Alpha Virtual Machine (AVM).

## Repository Structure

The project is organized sequentially by compiler construction phases:

* **`Phase1/` — Lexical Analysis:** Tokenizes Alpha source code using Flex (`scanner.l`), handling keywords, identifiers, constants, strings, operators, and nested comments.
* **`Phase2/` — Syntax Analysis & Symbol Table:** Parses token streams using Bison (`parser.y`) against the Alpha context-free grammar and manages variable/function scopes via a hash-based Symbol Table.
* **`Phase3/` — Intermediate Code Generation:** Translates syntax constructs into three-address code (quads), handling expressions, short-circuit boolean evaluation, control flow (`if`, `while`, `for`), and function definitions/calls.
* **`Phase45/` — Target Code Generation & Virtual Machine:** Converts intermediate quads into final target bytecode (`alpha.out`) and executes the binary on the Alpha Virtual Machine (AVM).

## Prerequisites

To build and run the compiler, ensure you have the following tools installed on a Linux/Unix environment:

* **GCC / G++**
* **Flex** (Lexical Analyzer Generator)
* **Bison** (Parser Generator)
* **Make**

## Build & Usage

### 1. Building the Compiler
Navigate to the final phase directory (`Phase45`) and compile the project using `make`:

```bash
cd Phase45
make
```

### 2. Compiling an Alpha Source File
Run the compiler executable against an `.asc` (Alpha source) file:

```bash
./compiler <path/to/input.asc>
```
* **Outputs:** Generates the readable intermediate quads file and the compiled binary (`alpha.out`).

### 3. Running the Virtual Machine
Execute the generated binary using the Alpha Virtual Machine:

```bash
./avm alpha.out
```

## Authors

* **zigouris3** — [GitHub Profile](https://github.com/zigouris3)
* *(Add team members here if applicable)*
