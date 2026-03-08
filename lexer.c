/*
Name : SANGAMESH ITIGATTI
Date : 12/11/2025
Description : Lexer implementation for C17 language standard
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

// External variables used across multiple files
extern int top, count;
extern int flag1, flag2, flag3, flag4, flag5;

// List of C17 keywords
static const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

// Single-character operators and special characters
static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

// Initialize lexer by opening the source file
FILE *initializeLexer(const char* filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Failed to open file");
        return NULL;
    }
    return fp;
}

// Check if a string is a keyword
int isKeyword(const char* str) {
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1; // Keyword found
        }
    }
    return 0; // Not a keyword
}

// Check if a character is an operator
int isOperator(const char ch) {
    for (int i = 0; i < 12; i++) {
        if (ch == operators[i]) {
            return 1;
        }
    }
    return 0;
}

// Check if a character is a special character
int isSpecialCharacter(char ch) {
    for (int i = 0; i < 9; i++) {
        if (ch == specialCharacters[i]) {
            return 1;
        }
    }
    return 0;
}

// Check if a character is an alphabet (a-z, A-Z)
int is_alpha(int ch) {
    return ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'));
}

// Check if a character is a digit (0-9)
int is_digit(int ch) {
    return (ch >= '0' && ch <= '9');
}

// Check if a string represents a decimal constant
int isConstant(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!is_digit(str[i])) return 0; // Non-digit found
    }
    return 1;
}

// Check if a string is a valid hexadecimal constant
int check_constant(const char* str) {
    int i = 2; // Skip "0x" or "0X"
    if (str[i] == '\0') return 0; // Empty after 0x

    for (; str[i] != '\0'; i++) {
        if (!((str[i] >= 'a' && str[i] <= 'f') || (str[i] >= 'A' && str[i] <= 'F') || isdigit(str[i]))) {
            return 0; // Invalid hex character
        }
    }
    return 1;
}

// Check if a string is a valid octal constant
int check_octa(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '7') {
            return 0; // Invalid octal digit
        }
    }
    return 1;
}

// Check if a string represents a float constant
int check_float(const char *str) {
    int length = strlen(str);
    int dot_found = 0;

    // Look for dot in string
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            dot_found = 1;
            break;
        }
    }

    // Check last character for 'f' or numeric value
    if (dot_found) {
        if (str[length - 1] == 'f' || str[length - 1] == 'F') {
            return 1;
        }
        if (is_digit(str[length - 1]) || str[length - 1] == '.') {
            return 1;
        }
    }
    return 0;
}

// Check if a string is a valid binary constant
int check_binary(const char* str) {
    if (str[0] == '0' && (str[1] == 'b' || str[1] == 'B')) {
        for (int i = 2; str[i] != '\0'; i++) {
            if (str[i] != '0' && str[i] != '1') {
                return 0; // Invalid binary digit
            }
        }
        return 1;
    }
    return 0;
}

// Main lexer function: get next token from source file
Token getNextToken(FILE *sourceFile) {
    Token token1 = {0};
    int ch;
    int l = 0;

    while ((ch = fgetc(sourceFile)) != EOF) {

        // Skip spaces and tabs
        if (ch == ' ' || ch == '\t') continue;

        // Track line numbers
        if (ch == '\n') {
            count++;
            continue;
        }

        // Skip preprocessor directives
        if (ch == '#') {
            while ((ch = fgetc(sourceFile)) != EOF && ch != '\n');
            if (ch == '\n') count++;
            continue;
        }

        // Handle string literals
        if (ch == '"') {
            token1.lexeme[l++] = ch;
            while ((ch = fgetc(sourceFile)) != EOF && ch != '"') {
                token1.lexeme[l++] = ch;
            }
            if (ch == EOF) { // Unclosed string
                token1.type = UNKNOWN;
                strcpy(token1.lexeme, "Unclosed string literal");
                return token1;
            }
            token1.lexeme[l++] = '"';
            token1.lexeme[l] = '\0';
            token1.type = STRING_LITERAL;
            return token1;
        }

        // Handle comments
        if (ch == '/') {
            int next_ch = fgetc(sourceFile);
            if (next_ch == '/') {  // Single-line comment
                while ((ch = fgetc(sourceFile)) != EOF && ch != '\n');
                if (ch == '\n') count++;
                continue;
            } else if (next_ch == '*') {  // Multi-line comment
                int last = 0;
                while ((ch = fgetc(sourceFile)) != EOF) {
                    if (ch == '\n') count++;
                    if (last == '*' && ch == '/') break;
                    last = ch;
                }
                continue;
            } else {  // Not a comment, it's an operator
                ungetc(next_ch, sourceFile);
                token1.type = OPERATOR;
                token1.lexeme[0] = '/';
                token1.lexeme[1] = '\0';
                return token1;
            }
        }

        // Operators
        if (isOperator(ch)) {
            token1.type = OPERATOR;
            token1.lexeme[0] = ch;
            token1.lexeme[1] = '\0';
            return token1;
        }

        // Special characters
        if (isSpecialCharacter(ch)) {
            token1.type = SPECIAL_CHARACTER;
            token1.lexeme[0] = ch;
            token1.lexeme[1] = '\0';
            return token1;
        }

        // Identifiers or keywords
        if (isalpha(ch) || ch == '_') {
            do {
                token1.lexeme[l++] = ch;
                ch = fgetc(sourceFile);
            } while (isalnum(ch) || ch == '_');
            token1.lexeme[l] = '\0';
            ungetc(ch, sourceFile);
            categorizeToken(&token1);
            return token1;
        }

        // Numeric constants
        if (isdigit(ch)) {
            token1.lexeme[l++] = ch;
            ch = fgetc(sourceFile);
            while (isalnum(ch) || ch == '_' || ch == '.') {
                token1.lexeme[l++] = ch;
                ch = fgetc(sourceFile);
            }
            token1.lexeme[l] = '\0';
            ungetc(ch, sourceFile);
            categorizeToken(&token1);
            return token1;
        }
    }

    // End of file
    token1.type = END_OF_FILE;
    return token1;
}

// Categorize token into keyword, identifier, constant, or unknown
void categorizeToken(Token* token) {
    if (isKeyword(token->lexeme)) {
        token->type = KEYWORD;
        return;
    }

    if (isalpha(token->lexeme[0]) || token->lexeme[0] == '_') {
        token->type = IDENTIFIER;
        return;
    }

    if (isConstant(token->lexeme)) {
        token->type = CONSTANT;
        return;
    }

    if (token->lexeme[0] == '0' && (token->lexeme[1] == 'x' || token->lexeme[1] == 'X')) {
        if (check_constant(token->lexeme)) {
            token->type = CONSTANT;
        } else {
            flag1 = 1; // Invalid hex constant
            token->type = UNKNOWN;
        }
        return;
    }

    if (token->lexeme[0] == '0' && token->lexeme[1] != '\0' &&
        token->lexeme[1] != 'x' && token->lexeme[1] != 'X' &&
        token->lexeme[1] != 'b' && token->lexeme[1] != 'B') {
        if (check_octa(token->lexeme)) {
            token->type = CONSTANT;
        } else {
            flag2 = 1; // Invalid octal constant
            token->type = UNKNOWN;
        }
        return;
    }

    if (token->lexeme[0] == '0' && (token->lexeme[1] == 'b' || token->lexeme[1] == 'B')) {
        if (check_binary(token->lexeme)) {
            token->type = CONSTANT;
        } else {
            flag3 = 1; // Invalid binary constant
            token->type = UNKNOWN;
        }
        return;
    }

    if (check_float(token->lexeme)) {
        token->type = CONSTANT;
        return;
    } else {
        if (strchr(token->lexeme, '.')) {
            flag4 = 1; // Malformed float
            token->type = UNKNOWN;
            return;
        }
    }

    token->type = UNKNOWN; // If none of the above
}

// Convert token type enum to string for display
const char* tokenTypeToString(TokenType type) {
    switch (type) {
        case KEYWORD: return "Keyword";
        case OPERATOR: return "Operator";
        case SPECIAL_CHARACTER: return "Special Character";
        case CONSTANT: return "Constant";
        case IDENTIFIER: return "Identifier";
        case STRING_LITERAL: return "String Literal";
        case UNKNOWN: return "Unknown";
        case END_OF_FILE: return "End of File";
        default: return "Unknown";
    }
}
