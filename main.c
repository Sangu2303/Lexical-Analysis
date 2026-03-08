/* 
Name : SANGAMESH ITIGATTI
Project name: Lexical Analyzer
Date : 12/11/2025
Description: Main driver program for C17 lexical analyzer.
             Reads a source file, tokenizes it, and checks for errors like
             unknown tokens and mismatched brackets.
*/

#include <stdio.h>
#include "lexer.h"

// Global variables for bracket stack and line counting
int top = -1;           // Stack top for bracket checking
char stack[100];        // Stack to store opening brackets
int count = 1;          // Line counter starts from 1
int flag1 = 0, flag2 = 0, flag3 = 0, flag4 = 0, flag5 = 0; // Error flags for constants

int main(int argc, char *argv[]) {
    // Check if source file is provided
    if (argc < 2) {
        printf("Usage: %s <filename.c>\n", argv[0]);
        return 1;
    }

    // Initialize lexer and open the source file
    FILE *fp = initializeLexer(argv[1]);
    if (!fp) return 1;

    Token token;

    // Read tokens until end of file
    while ((token = getNextToken(fp)).type != END_OF_FILE) {

        // Stop immediately on unknown token
        if (token.type == UNKNOWN) {
            break; // Unknown token found, will report after loop
        }

        // Bracket checking using a stack
        if (token.type == SPECIAL_CHARACTER) {
            char ch = token.lexeme[0];

            // Push opening brackets onto stack
            if (ch == '{' || ch == '[' || ch == '(') {
                stack[++top] = ch;
            }
            // Check for closing brackets
            else if (ch == '}' || ch == ']' || ch == ')') {
                if (top == -1) { // No matching opening bracket
                    printf("ERROR in line %d : Unmatched closing bracket '%c'\n", count, ch);
                    return 0;
                }
                char open = stack[top--];
                if ((ch == '}' && open != '{') || (ch == ']' && open != '[') || (ch == ')' && open != '(')) {
                    printf("Character '%c' does not match '%c'\n", ch, open);
                    printf("ERROR in line %d : Mismatched bracket '%c'\n", count, ch);
                    return 0;
                }
            }
        }

        // Print token type and lexeme
        printf("%-25s : %s\n", tokenTypeToString(token.type), token.lexeme);
    }

    // Report unknown token error if found
    if(token.type == UNKNOWN) {
        printf("ERROR in line %d : %s\n", count, token.lexeme);
        return 0;
    }

    // Report constant-related errors based on flags set in lexer
    if (flag1) printf("ERROR in line %d : invalid suffix on hexadecimal constant\n", count);
    if (flag2) printf("ERROR in line %d : invalid suffix on octal constant\n", count);
    if (flag3) printf("ERROR in line %d : invalid suffix on binary constant\n", count);
    if (flag4) printf("ERROR in line %d : invalid suffix on floating constant\n", count);

    return 0; // Program completed successfully
}
