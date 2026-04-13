# GeneriC - AST + Intermediate Code Generator (PE6 + Assignment 2)

CC = gcc
FLEX = flex
BISON = bison
CFLAGS = -Wall -Wextra -std=c11 -I./src -I./build

SRC_DIR = ./src
BUILD_DIR = ./build

# Source files
PARSER_Y = $(SRC_DIR)/parser.y
LEXER_L  = $(SRC_DIR)/lexer.l
MAIN_C   = $(SRC_DIR)/main.c
AST_C    = $(SRC_DIR)/ast.c
ICG_C    = $(SRC_DIR)/icg.c

# Generated files
PARSER_C = $(BUILD_DIR)/parser.tab.c
PARSER_H = $(BUILD_DIR)/parser.tab.h
LEXER_C  = $(BUILD_DIR)/lex.yy.c

# Output
TARGET = $(BUILD_DIR)/generic_parser

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(PARSER_C) $(LEXER_C) $(MAIN_C) $(AST_C) $(ICG_C)
	$(CC) $(CFLAGS) -o $@ $^

$(PARSER_C) $(PARSER_H): $(PARSER_Y) | $(BUILD_DIR)
	$(BISON) -d -o $(PARSER_C) $<

$(LEXER_C): $(LEXER_L) $(PARSER_H) | $(BUILD_DIR)
	$(FLEX) -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(BUILD_DIR)/*

test: $(TARGET)
	@echo "=== Test 1: Arithmetic + assignment ==="
	@./$(TARGET) input/test1.gc || true
	@echo ""
	@echo "=== Test 2: if-else ==="
	@./$(TARGET) input/test2_if_else.gc || true
	@echo ""
	@echo "=== Test 3: do-while + nested if-else ==="
	@./$(TARGET) input/test3_do_while.gc || true
