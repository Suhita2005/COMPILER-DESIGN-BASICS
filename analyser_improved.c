#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_KEYWORDS 32

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_DELIMITER,
    TOKEN_PREPROCESSOR,
    TOKEN_STRING,
    TOKEN_COMMENT,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
    int line;
    int column;
} Token;

const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "double", "char", "void", "return", "if", "else", 
    "while", "for", "do", "switch", "case", "break", "continue", 
    "default", "struct", "union", "enum", "typedef", "sizeof", 
    "const", "static", "extern", "volatile", "register", "unsigned", 
    "signed", "long", "short", "goto", "auto"
};

const char* operators[] = {
    "+", "-", "*", "/", "%", "=", "==", "!=", ">", "<", ">=", "<=", 
    "&&", "||", "!", "&", "|", "^", "~", "<<", ">>", "+=", "-=", 
    "*=", "/=", "%=", "++", "--", "->", ".", "?:"
};

const char* delimiters[] = {
    "(", ")", "{", "}", "[", "]", ";", ",", ".", "->", "::"
};

int is_operator_char(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || 
           c == '=' || c == '!' || c == '>' || c == '<' || c == '&' || 
           c == '|' || c == '^' || c == '~' || c == '?' || c == ':';
}

int is_delimiter_char(char c) {
    return c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || 
           c == ']' || c == ';' || c == ',' || c == '.';
}

int is_keyword(const char* str) {
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (keywords[i] && strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(const char* str) {
    int num_operators = sizeof(operators) / sizeof(operators[0]);
    for (int i = 0; i < num_operators; i++) {
        if (strcmp(str, operators[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_delimiter(const char* str) {
    int num_delimiters = sizeof(delimiters) / sizeof(delimiters[0]);
    for (int i = 0; i < num_delimiters; i++) {
        if (strcmp(str, delimiters[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_token(Token token) {
    const char* type_str;
    switch (token.type) {
        case TOKEN_KEYWORD:       type_str = "KEYWORD"; break;
        case TOKEN_OPERATOR:      type_str = "OPERATOR"; break;
        case TOKEN_IDENTIFIER:    type_str = "IDENTIFIER"; break;
        case TOKEN_NUMBER:        type_str = "NUMBER"; break;
        case TOKEN_DELIMITER:     type_str = "DELIMITER"; break;
        case TOKEN_PREPROCESSOR:  type_str = "PREPROCESSOR"; break;
        case TOKEN_STRING:        type_str = "STRING"; break;
        case TOKEN_COMMENT:       type_str = "COMMENT"; break;
        default:                  type_str = "UNKNOWN"; break;
    }
    printf("Line %d, Col %d: %-12s - %s\n", token.line, token.column, type_str, token.value);
}

void analyze_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }

    char current_char;
    char buffer[MAX_TOKEN_LENGTH];
    int buffer_index = 0;
    int line = 1, column = 1;
    int token_start_line = 1, token_start_column = 1;
    int in_string = 0;
    int in_comment = 0;
    int in_preprocessor = 0;

    while ((current_char = fgetc(file)) != EOF) {
        if (in_comment) {
            if (current_char == '\n') {
                in_comment = 0;
                line++;
                column = 1;
            } else {
                column++;
            }
            continue;
        }

        if (in_string) {
            if (current_char == '"') {
                buffer[buffer_index] = '\0';
                Token token;
                strcpy(token.value, buffer);
                token.type = TOKEN_STRING;
                token.line = token_start_line;
                token.column = token_start_column;
                print_token(token);
                buffer_index = 0;
                in_string = 0;
            } else if (current_char == '\\') {
                if (buffer_index < MAX_TOKEN_LENGTH - 2) {
                    buffer[buffer_index++] = current_char;
                    char next_char = fgetc(file);
                    if (next_char != EOF) {
                        buffer[buffer_index++] = next_char;
                        column += 2;
                    }
                }
            } else {
                if (buffer_index < MAX_TOKEN_LENGTH - 1) {
                    buffer[buffer_index++] = current_char;
                }
                column++;
            }
            continue;
        }

        if (in_preprocessor) {
            if (current_char == '\n') {
                buffer[buffer_index] = '\0';
                Token token;
                strcpy(token.value, buffer);
                token.type = TOKEN_PREPROCESSOR;
                token.line = token_start_line;
                token.column = token_start_column;
                print_token(token);
                buffer_index = 0;
                in_preprocessor = 0;
                line++;
                column = 1;
            } else {
                if (buffer_index < MAX_TOKEN_LENGTH - 1) {
                    buffer[buffer_index++] = current_char;
                }
                column++;
            }
            continue;
        }

        if (current_char == '#') {
            if (column == 1) {
                in_preprocessor = 1;
                token_start_line = line;
                token_start_column = column;
                buffer_index = 0;
                if (buffer_index < MAX_TOKEN_LENGTH - 1) {
                    buffer[buffer_index++] = current_char;
                }
                column++;
                continue;
            }
        }

        if (current_char == '"') {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                Token token;
                strcpy(token.value, buffer);
                token.line = token_start_line;
                token.column = token_start_column;

                if (is_keyword(buffer)) {
                    token.type = TOKEN_KEYWORD;
                } else if (isdigit(buffer[0])) {
                    token.type = TOKEN_NUMBER;
                } else {
                    token.type = TOKEN_IDENTIFIER;
                }
                print_token(token);
                buffer_index = 0;
            }
            in_string = 1;
            token_start_line = line;
            token_start_column = column;
            buffer_index = 0;
            column++;
            continue;
        }

        if (current_char == '/' && !in_comment) {
            char next_char = fgetc(file);
            if (next_char == '/') {
                in_comment = 1;
                column += 2;
                continue;
            } else if (next_char == '*') {
                in_comment = 1;
                column += 2;
                while ((current_char = fgetc(file)) != EOF) {
                    column++;
                    if (current_char == '*') {
                        char next_next_char = fgetc(file);
                        if (next_next_char == '/') {
                            column++;
                            break;
                        } else {
                            ungetc(next_next_char, file);
                        }
                    }
                    if (current_char == '\n') {
                        line++;
                        column = 1;
                    }
                }
                continue;
            } else {
                ungetc(next_char, file);
            }
        }

        if (isspace(current_char)) {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                Token token;
                strcpy(token.value, buffer);
                token.line = token_start_line;
                token.column = token_start_column;

                if (is_keyword(buffer)) {
                    token.type = TOKEN_KEYWORD;
                } else if (is_operator(buffer)) {
                    token.type = TOKEN_OPERATOR;
                } else if (isdigit(buffer[0])) {
                    token.type = TOKEN_NUMBER;
                } else {
                    token.type = TOKEN_IDENTIFIER;
                }
                print_token(token);
                buffer_index = 0;
            }
            if (current_char == '\n') {
                line++;
                column = 1;
            } else {
                column++;
            }
            continue;
        }

        if (is_operator_char(current_char) || is_delimiter_char(current_char)) {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                Token token;
                strcpy(token.value, buffer);
                token.line = token_start_line;
                token.column = token_start_column;

                if (is_keyword(buffer)) {
                    token.type = TOKEN_KEYWORD;
                } else if (isdigit(buffer[0])) {
                    token.type = TOKEN_NUMBER;
                } else {
                    token.type = TOKEN_IDENTIFIER;
                }
                print_token(token);
                buffer_index = 0;
            }

            char op_buffer[3] = {current_char, '\0', '\0'};
            char next_char = fgetc(file);
            
            if (next_char != EOF && (is_operator_char(next_char) || 
                (current_char == '-' && next_char == '>') ||
                (current_char == ':' && next_char == ':'))) {
                op_buffer[1] = next_char;
                op_buffer[2] = '\0';
                
                if (is_operator(op_buffer) || is_delimiter(op_buffer)) {
                    Token token;
                    strcpy(token.value, op_buffer);
                    token.type = is_operator(op_buffer) ? TOKEN_OPERATOR : TOKEN_DELIMITER;
                    token.line = line;
                    token.column = column;
                    print_token(token);
                    column += 2;
                    continue;
                } else {
                    ungetc(next_char, file);
                }
            } else if (next_char != EOF) {
                ungetc(next_char, file);
            }

            Token token;
            strcpy(token.value, op_buffer);
            token.type = is_operator(op_buffer) ? TOKEN_OPERATOR : TOKEN_DELIMITER;
            token.line = line;
            token.column = column;
            print_token(token);
            column++;
            continue;
        }

        if (buffer_index == 0) {
            token_start_line = line;
            token_start_column = column;
        }

        if (buffer_index < MAX_TOKEN_LENGTH - 1) {
            buffer[buffer_index++] = current_char;
        }
        column++;
    }

    if (buffer_index > 0) {
        buffer[buffer_index] = '\0';
        Token token;
        strcpy(token.value, buffer);
        token.line = token_start_line;
        token.column = token_start_column;

        if (is_keyword(buffer)) {
            token.type = TOKEN_KEYWORD;
        } else if (isdigit(buffer[0])) {
            token.type = TOKEN_NUMBER;
        } else {
            token.type = TOKEN_IDENTIFIER;
        }
        print_token(token);
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        printf("Example: %s input.c\n", argv[0]);
        return 1;
    }

    printf("Lexical Analysis of '%s':\n", argv[1]);
    printf("============================\n");
    analyze_file(argv[1]);
    printf("============================\n");
    printf("Analysis complete.\n");

    return 0;
}
