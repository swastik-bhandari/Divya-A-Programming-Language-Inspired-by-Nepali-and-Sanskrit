# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall

# Sources
LEXER_SRC := Lexer/divya_lexer.cpp
PARSER_SRC := Parser/divya_parser.cpp
MAIN_SRC := main.cpp

# Headers
LEXER_HDR := Lexer/divya_lexer.h
PARSER_HDR := Parser/divya_parser.h

# Generated files
EXEC_CPP := executable.cpp
COMPILER := divya_compiler
PROGRAM := program

# Default target
.PHONY: all run clean

all: run

# Step 1: Compile main.cpp with lexer/parser to create divya_compiler
$(COMPILER): $(MAIN_SRC) $(LEXER_SRC) $(PARSER_SRC) $(LEXER_HDR) $(PARSER_HDR)
	$(CXX) $(CXXFLAGS) $(MAIN_SRC) $(LEXER_SRC) $(PARSER_SRC) -o $(COMPILER)

# Step 2: Generate executable.cpp by running divya_compiler
$(EXEC_CPP): $(COMPILER) divya_source_code.div
	./$(COMPILER)

# Step 3: Compile executable.cpp to actual program
$(PROGRAM): $(EXEC_CPP)
	$(CXX) $(CXXFLAGS) $(EXEC_CPP) -o $(PROGRAM)

# Step 4: Run the program
run: $(PROGRAM)
	./$(PROGRAM)

# Clean
clean:
	rm -f $(COMPILER) $(PROGRAM) $(EXEC_CPP) tokens.div
