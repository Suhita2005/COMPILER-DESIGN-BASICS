# Simple Lexical Analyzer

A C program that performs lexical analysis on C source code files, identifying and categorizing tokens such as keywords, operators, identifiers, numbers, delimiters, preprocessor directives, and string literals.

## Features

- **Token Recognition**: Identifies various token types including:
  - Keywords (int, float, if, else, while, for, etc.)
  - Operators (+, -, *, /, ==, !=, &&, ||, etc.)
  - Identifiers (variable names, function names)
  - Numbers (integer and floating-point)
  - Delimiters (parentheses, braces, brackets, semicolons, commas)
  - Preprocessor directives (#include, #define, etc.)
  - String literals (text enclosed in quotes)
  - Comments (both single-line and multi-line)

- **Position Tracking**: Reports the line and column position of each token
- **Multi-character Operators**: Handles compound operators like `==`, `+=`, `++`, `->`, etc.
- **String Handling**: Properly processes escape sequences within string literals
- **Comment Handling**: Skips both single-line (`//`) and multi-line (`/* */`) comments

## Files

- `analyser_improved.c` - The main lexical analyzer source code
- `analyser_clean.c` - Basic version without advanced string/comment handling
- `sample.c` - Sample C file for testing
- `README.md` - This documentation file

## Compilation

```bash
gcc -o analyser_improved analyser_improved.c
```

## Usage

```bash
./analyser_improved <filename>
```

Example:
```bash
./analyser_improved sample.c
```

## Output Format

The analyzer outputs tokens in the following format:
```
Line X, Col Y: TOKEN_TYPE   - token_value
```

Where:
- `X` is the line number (1-based)
- `Y` is the column number (1-based)  
- `TOKEN_TYPE` is one of: KEYWORD, OPERATOR, IDENTIFIER, NUMBER, DELIMITER, PREPROCESSOR, STRING, COMMENT
- `token_value` is the actual token text

## Example Output

```
Lexical Analysis of 'sample.c':
============================
Line 1, Col 1: PREPROCESSOR - #include <stdio.h>
Line 3, Col 1: KEYWORD      - int
Line 3, Col 5: IDENTIFIER   - main
Line 3, Col 9: DELIMITER    - (
Line 3, Col 10: DELIMITER    - )
Line 3, Col 12: DELIMITER    - {
Line 4, Col 5: KEYWORD      - int
Line 4, Col 9: IDENTIFIER   - x
Line 4, Col 11: OPERATOR     - =
Line 4, Col 13: NUMBER       - 10
Line 4, Col 15: DELIMITER    - ;
...
============================
Analysis complete.
```

## Implementation Details

### Token Types
The analyzer defines the following token types:
- `TOKEN_KEYWORD` - C language keywords
- `TOKEN_OPERATOR` - Mathematical and logical operators
- `TOKEN_IDENTIFIER` - Variable and function names
- `TOKEN_NUMBER` - Numeric literals
- `TOKEN_DELIMITER` - Punctuation and grouping symbols
- `TOKEN_PREPROCESSOR` - Preprocessor directives
- `TOKEN_STRING` - String literals
- `TOKEN_COMMENT` - Code comments
- `TOKEN_UNKNOWN` - Unrecognized tokens

### Algorithm
1. **File Reading**: Reads the input file character by character
2. **Token Building**: Accumulates characters into a buffer until a token boundary is found
3. **Token Classification**: Identifies the token type based on the content
4. **Output**: Prints the token with its position and type
5. **Special Handling**: Processes strings, comments, and preprocessor directives separately

### Supported C Features
- All standard C keywords
- Arithmetic, logical, and bitwise operators
- Compound operators (+=, -=, *=, /=, %=, ++, --)
- Pointer operators (->, ., *)
- Array and function call delimiters
- Preprocessor directives starting with #
- String literals with escape sequences
- Both single-line and multi-line comments

## Limitations

- Does not handle trigraphs
- Limited to ASCII characters
- No support for Unicode string literals
- Does not validate C syntax (only performs lexical analysis)
- Fixed token length limit (100 characters)

## Future Enhancements

- Support for more C features (enums, structs, unions)
- Symbol table construction
- Error recovery and reporting
- Support for other programming languages
- GUI interface for visualization
