/*
 * Lab 1: Implementation of Lexical Analyzer
 * Identifies keywords, identifiers, operators, numbers, and symbols
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 100

char *keywords[] = {"int","float","char","double","void","if","else","while",
                    "for","do","return","break","continue","switch","case",
                    "struct","typedef","include","main","printf","scanf"};
int num_keywords = 20;

int isKeyword(char *word) {
    for (int i = 0; i < num_keywords; i++)
        if (strcmp(keywords[i], word) == 0) return 1;
    return 0;
}

int isOperator(char ch) {
    char ops[] = "+-*/=%<>&|!^~";
    for (int i = 0; ops[i]; i++)
        if (ch == ops[i]) return 1;
    return 0;
}

int isDelimiter(char ch) {
    char delims[] = " \t\n;,(){}[]";
    for (int i = 0; delims[i]; i++)
        if (ch == delims[i]) return 1;
    return 0;
}

void analyze(char *src) {
    int i = 0, j;
    int len = strlen(src);

    printf("\n%-20s %-15s\n", "Token", "Type");
    printf("------------------------------------\n");

    while (i < len) {
        /* Skip whitespace */
        if (isspace(src[i])) { i++; continue; }

        /* String literal */
        if (src[i] == '"') {
            char str[MAX] = "\"";
            i++;
            while (i < len && src[i] != '"') { strncat(str, &src[i], 1); i++; }
            strcat(str, "\""); i++;
            printf("%-20s %-15s\n", str, "String Literal");
            continue;
        }

        /* Number */
        if (isdigit(src[i])) {
            char num[MAX] = "";
            while (i < len && (isdigit(src[i]) || src[i] == '.')) { strncat(num, &src[i], 1); i++; }
            printf("%-20s %-15s\n", num, "Number");
            continue;
        }

        /* Identifier or keyword */
        if (isalpha(src[i]) || src[i] == '_') {
            char word[MAX] = "";
            while (i < len && (isalnum(src[i]) || src[i] == '_')) { strncat(word, &src[i], 1); i++; }
            printf("%-20s %-15s\n", word, isKeyword(word) ? "Keyword" : "Identifier");
            continue;
        }

        /* Two-char operators */
        if (i + 1 < len) {
            char two[3] = {src[i], src[i+1], '\0'};
            if (strcmp(two,"==")==0 || strcmp(two,"!=")==0 || strcmp(two,">=")==0 ||
                strcmp(two,"<=")==0 || strcmp(two,"&&")==0 || strcmp(two,"||")==0 ||
                strcmp(two,"++")==0 || strcmp(two,"--")==0 || strcmp(two,"+=")==0 ||
                strcmp(two,"-=")==0) {
                printf("%-20s %-15s\n", two, "Operator");
                i += 2; continue;
            }
        }

        /* Single-char operator */
        if (isOperator(src[i])) {
            char op[2] = {src[i], '\0'};
            printf("%-20s %-15s\n", op, "Operator");
            i++; continue;
        }

        /* Delimiter */
        if (isDelimiter(src[i])) {
            if (src[i] != ' ' && src[i] != '\t' && src[i] != '\n') {
                char d[2] = {src[i], '\0'};
                printf("%-20s %-15s\n", d, "Delimiter");
            }
            i++; continue;
        }

        /* Unknown */
        char u[2] = {src[i], '\0'};
        printf("%-20s %-15s\n", u, "Unknown");
        i++;
    }
}

int main() {
    char source[1000];
    printf("=== Lexical Analyzer ===\n");
    printf("Enter source code (end with #):\n");

    int i = 0, ch;
    while ((ch = getchar()) != '#' && i < 999) source[i++] = ch;
    source[i] = '\0';

    analyze(source);
    return 0;
}
