# Compiler – Binary Search Tree and Traversals (P1)

## Project Overview

This project implements a binary search tree (BST) in C++ that processes, organizes, and stores character strings based on the ASCII value of their first character. The program supports multiple input methods, validates incoming data, dynamically constructs a binary search tree, and generates structured output using three distinct tree traversal algorithms.

## Purpose

The purpose of this project is to demonstrate fundamental principles of data structures, algorithm implementation, string manipulation, file input/output, and modular software design. The project establishes a foundation in tree construction and traversal techniques that are utilized in subsequent stages of compiler development, particularly parse tree construction and syntax analysis.

## Key Features

- Dynamic binary search tree construction.
- ASCII-based node ordering and string classification.
- Grouping of strings that share the same initial character.
- Preservation of original string insertion order within individual nodes.
- Level-order, preorder, and postorder traversal algorithms.
- Hierarchical output formatting based on node depth.
- Automated generation of traversal output files.
- Input character validation.
- Command-line argument validation and error handling.
- Support for file-based input and standard input (stdin).
- Modular separation of tree construction, traversal, and input processing.

## System Architecture

The program operates through four primary stages:

1. **Input Processing:** Processes command-line arguments, determines the input source, and establishes the output filenames.
2. **Input Validation:** Validates incoming character strings against the permitted character set.
3. **Tree Construction:** Dynamically constructs an unbalanced binary search tree using the decimal ASCII value of each string's first character. Strings sharing the same key are stored within the corresponding node in their original insertion order.
4. **Tree Traversal:** Executes three independent traversal algorithms and writes the results to their respective output files.

## Tree Traversal Algorithms

| Algorithm | Traversal Order |
|---|---|
| Level-order | Processes nodes level by level, from left to right. |
| Preorder | Processes the root, left subtree, and right subtree. |
| Postorder | Processes the left subtree, right subtree, and root. |

Each traversal produces a hierarchical representation of the tree, using four spaces of indentation per depth level.

## Technologies and Concepts

- C++
- GNU Make
- Binary Search Trees (BST)
- Tree Traversal Algorithms
- ASCII Character Encoding
- Dynamic Memory Allocation
- Pointers and Linked Data Structures
- String Manipulation
- File Input/Output
- Command-Line Interfaces
- Input Validation
- Error Handling
- Modular Software Design

## Compilation

Compile the project using the provided Makefile:

```bash
make
```

## Execution

Execute the program using an input file:

```bash
./P1 input.txt
```

Alternatively, provide input through standard input:

```bash
./P1
```

Press `Ctrl+D` to indicate the end of keyboard input.

Input redirection is also supported:

```bash
./P1 < input.txt
```

## Program Output

The program generates three output files corresponding to the implemented traversal algorithms:

```text
input.txt.levelorder
input.txt.preorder
input.txt.postorder
```

When using standard input, the default output filenames are:

```text
out.levelorder
out.preorder
out.postorder
```

Each output file contains the following information for every node:

- Node depth.
- Decimal ASCII key.
- Associated character strings.
- Hierarchical indentation.

## Testing

The project is designed to accommodate the following test scenarios:

- Empty input.
- Single-node tree construction.
- Multiple-node tree construction.
- Strings sharing identical initial characters.
- Preservation of string insertion order.
- Variable whitespace separators.
- Invalid input characters.
- Invalid command-line arguments.
- File-based and standard input processing.
- Traversal ordering and output formatting.

## Academic Context

This project was developed as part of a university-level Program Translation course and represents the foundational stage of a multi-stage compiler development project. It introduces tree-based data structures and traversal techniques that are applicable to subsequent compiler components.
