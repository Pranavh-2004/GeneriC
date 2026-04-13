# GeneriC - AST + Three-Address Code Generator (PE6 + Assignment 2)

A Flex/Bison-based parser that:

- builds an AST (extension of PE5), and
- generates three-address intermediate code in quadruple format (PE6)

for:

- arithmetic expressions
- assignment statements
- `if (C) {S} else {S}`
- `do {S} while (C);`

Quadruple format for each instruction:

```text
(op, arg1, arg2, result)
```

## Grammar Coverage

- `S -> assignment;`
- `S -> if (C) {S} else {S}`
- `S -> do {S} while (C);`
- `C -> operand rel operand`
- `rel -> < | > | <= | >= | == | !=`

## Build

```bash
make
```

## Usage

```bash
./build/generic_parser <input_file>
./build/generic_parser
```

## Example

```bash
./build/generic_parser input/test3_do_while.gc
```

## Test

```bash
make test
```

## Clean

```bash
make clean
```

## Project Structure

```text
GeneriC/
├── src/
│   ├── lexer.l
│   ├── parser.y
│   ├── ast.c
│   ├── ast.h
│   ├── icg.c
│   ├── icg.h
│   └── main.c
├── input/
│   ├── test1.gc
│   ├── test2_if_else.gc
│   └── test3_do_while.gc
├── build/
├── Makefile
└── README.md
```
