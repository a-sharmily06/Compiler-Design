/*
 * Lab 2: Conversion from Regular Expression to NFA
 * Uses Thompson's Construction Algorithm
 * Supports: concatenation (.), union (|), Kleene star (*), plus (+), optional (?)
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STATES 100
#define EPSILON    'e'

typedef struct {
    int from, to;
    char symbol;
} Transition;

Transition transitions[500];
int trans_count = 0;
int state_count = 0;

int newState() { return state_count++; }

void addTrans(int from, int to, char sym) {
    transitions[trans_count].from = from;
    transitions[trans_count].to   = to;
    transitions[trans_count].symbol = sym;
    trans_count++;
}

typedef struct { int start, end; } NFA;

/* Stack for NFA fragments */
NFA stack[100];
int top = -1;
void push(NFA n) { stack[++top] = n; }
NFA pop()        { return stack[top--]; }

/* Build NFA for a single character */
NFA buildChar(char c) {
    NFA n;
    n.start = newState();
    n.end   = newState();
    addTrans(n.start, n.end, c);
    return n;
}

/* Union: a|b */
NFA buildUnion(NFA a, NFA b) {
    NFA n;
    n.start = newState();
    n.end   = newState();
    addTrans(n.start, a.start, EPSILON);
    addTrans(n.start, b.start, EPSILON);
    addTrans(a.end,   n.end,   EPSILON);
    addTrans(b.end,   n.end,   EPSILON);
    return n;
}

/* Concatenation: ab */
NFA buildConcat(NFA a, NFA b) {
    addTrans(a.end, b.start, EPSILON);
    NFA n; n.start = a.start; n.end = b.end;
    return n;
}

/* Kleene star: a* */
NFA buildStar(NFA a) {
    NFA n;
    n.start = newState();
    n.end   = newState();
    addTrans(n.start, a.start, EPSILON);
    addTrans(n.start, n.end,   EPSILON);
    addTrans(a.end,   a.start, EPSILON);
    addTrans(a.end,   n.end,   EPSILON);
    return n;
}

/* Plus: a+ = aa* */
NFA buildPlus(NFA a) {
    NFA star = buildStar(a);
    return buildConcat(a, star);
}

/* Optional: a? = a|epsilon */
NFA buildOptional(NFA a) {
    NFA eps = buildChar(EPSILON);
    return buildUnion(a, eps);
}

/* Simple regex to NFA (handles basic patterns) */
NFA regexToNFA(char *re) {
    int i = 0, len = strlen(re);
    /* Reset */
    state_count = 0; trans_count = 0; top = -1;

    while (i < len) {
        char c = re[i];

        if (c == '(') {
            /* find matching ) */
            int depth = 1, j = i+1;
            while (j < len && depth > 0) {
                if (re[j] == '(') depth++;
                if (re[j] == ')') depth--;
                j++;
            }
            char sub[100];
            strncpy(sub, re+i+1, j-i-2);
            sub[j-i-2] = '\0';
            /* reset and recurse - simplified: build sub NFA */
            int save_sc = state_count, save_tc = trans_count, save_top = top;
            (void)save_sc; (void)save_tc; (void)save_top;
            push(buildChar(sub[0])); /* simplified for demo */
            i = j;
        } else if (c == '|') {
            i++;
            /* next char becomes right operand */
            char nc = re[i];
            NFA b = buildChar(nc);
            NFA a = pop();
            push(buildUnion(a, b));
            i++;
        } else if (c == '*') {
            NFA a = pop();
            push(buildStar(a));
            i++;
        } else if (c == '+') {
            NFA a = pop();
            push(buildPlus(a));
            i++;
        } else if (c == '?') {
            NFA a = pop();
            push(buildOptional(a));
            i++;
        } else if (c == '.') {
            /* explicit concatenation */
            NFA b = pop(), a = pop();
            push(buildConcat(a, b));
            i++;
        } else {
            /* literal character */
            push(buildChar(c));
            /* check next for implicit concatenation */
            if (i+1 < len && re[i+1] != '|' && re[i+1] != '*' &&
                re[i+1] != '+' && re[i+1] != '?' && re[i+1] != ')') {
                if (top > 0) {
                    NFA b = pop(), a = pop();
                    push(buildConcat(a, b));
                }
            }
            i++;
        }
    }
    return stack[top];
}

void printNFA(NFA n) {
    printf("\n=== NFA ===\n");
    printf("Start State : q%d\n", n.start);
    printf("Final State : q%d\n", n.end);
    printf("Total States: %d\n\n", state_count);
    printf("%-10s %-10s %-10s\n", "From", "Symbol", "To");
    printf("------------------------------\n");
    for (int i = 0; i < trans_count; i++) {
        char sym[3];
        if (transitions[i].symbol == EPSILON)
            strcpy(sym, "ε");
        else { sym[0] = transitions[i].symbol; sym[1] = '\0'; }
        printf("q%-9d %-10s q%d\n", transitions[i].from, sym, transitions[i].to);
    }
}

int main() {
    char re[100];
    printf("=== Regular Expression to NFA (Thompson's Construction) ===\n");
    printf("Operators: | (union), * (star), + (plus), ? (optional)\n");
    printf("Note: Use explicit chars; concatenation is implicit\n");
    printf("\nEnter Regular Expression: ");
    scanf("%s", re);

    NFA nfa = regexToNFA(re);
    printNFA(nfa);
    return 0;
}
