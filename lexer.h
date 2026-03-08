#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

//////////////////////////
// Constants & Macros
//////////////////////////
#define MAX_KEYWORDS 20       // Maximum number of keywords in C17 standard
#define MAX_TOKEN_SIZE 100    // Maximum size of a token's lexeme

//////////////////////////
// Token Types Enumeration
//////////////////////////
typedef enum {
    KEYWORD,            // Reserved keywords (int, float, etc.)
    OPERATOR,           // Operators (+, -, *, /, etc.)
    SPECIAL_CHARACTER,  // Special characters ({}[](),;)
    CONSTANT,           // Numeric constants (integer, float, octal, hex, binary)
    IDENTIFIER,         // User-defined identifiers (variable, function names)
    STRING_LITERAL,     // String literals enclosed in quotes
    UNKNOWN,            // Unrecognized or invalid token
    BRACKET_ERROR,      // Mismatched bracket error (optional usage)
    END_OF_FILE         // End of source file
} TokenType;

//////////////////////////
// Token Structure
//////////////////////////
typedef struct {
    char lexeme[MAX_TOKEN_SIZE]; // Actual string of the token
    TokenType type;              // Type of the token
} Token;

//////////////////////////
// Function Prototypes
//////////////////////////

// Initialize the lexer and open the source file
FILE *initializeLexer(const char* filename);

// Retrieve the next token from the source file
Token getNextToken(FILE *sourceFile);

// Categorize a lexeme into its appropriate token type
void categorizeToken(Token* token);

// Check if a string is a keyword
int isKeyword(const char* str);

// Check if a character is an operator
int isOperator(const char ch);

// Check if a character is a special character
int isSpecialCharacter(char ch);

// Check if a string is a numeric constant
int isConstant(const char* str);

// Check if a string is a valid identifier
int isIdentifier(const char* str);

// Convert token type enum to a readable string
const char* tokenTypeToString(TokenType type);

// Validate hexadecimal constant
int check_constant(const char* str);

// Validate octal constant
int check_octa(const char *str);

// Validate floating-point constant
int check_float(const char *str);

// Validate binary constant
int check_binary(const char* str);

// Check if a character is alphabetic
int is_alpha(int ch);

// Check if a character is a digit
int is_digit(int ch);

#endif
