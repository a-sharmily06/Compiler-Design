/*
 * Lab 5: FIRST and FOLLOW Computation
 * Grammar uses uppercase for non-terminals, lowercase for terminals
 * '#' = epsilon, '$' = end of input
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD   30
#define MAX_LEN    50
#define MAX_NT     10
#define MAX_SET    30

char prod_lhs[MAX_PROD];
char prod_rhs[MAX_PROD][MAX_LEN];
int  prod_count;

char non_terminals[MAX_NT];
int  nt_count;

char FIRST[MAX_NT][MAX_SET];
int  FIRST_count[MAX_NT];

char FOLLOW[MAX_NT][MAX_SET];
int  FOLLOW_count[MAX_NT];

char start_symbol;

int isNT(char c) { return isupper(c); }

int ntIndex(char c) {
    for (int i = 0; i < nt_count; i++)
        if (non_terminals[i] == c) return i;
    return -1;
}

int addToSet(char *set, int *cnt, char c) {
    for (int i = 0; i < *cnt; i++) if (set[i] == c) return 0;
    set[(*cnt)++] = c;
    return 1;
}

int hasEpsilon(int idx) {
    for (int i = 0; i < FIRST_count[idx]; i++)
        if (FIRST[idx][i] == '#') return 1;
    return 0;
}

/* Compute FIRST(X) for a string X = X1 X2 ... Xn */
void computeFirstOfString(char *str, char *result, int *rcount) {
    int len = strlen(str);
    if (len == 0) { addToSet(result, rcount, '#'); return; }

    for (int i = 0; i < len; i++) {
        char Xi = str[i];
        if (Xi == '#') { addToSet(result, rcount, '#'); break; }

        if (!isNT(Xi)) {
            /* Terminal */
            addToSet(result, rcount, Xi);
            break;
        }

        /* Non-terminal */
        int idx = ntIndex(Xi);
        int had_eps = 0;
        for (int j = 0; j < FIRST_count[idx]; j++) {
            if (FIRST[idx][j] == '#') { had_eps = 1; continue; }
            addToSet(result, rcount, FIRST[idx][j]);
        }
        if (!had_eps) break;
        if (i == len - 1) addToSet(result, rcount, '#');
    }
}

void computeFIRST() {
    memset(FIRST_count, 0, sizeof(FIRST_count));
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 0; p < prod_count; p++) {
            char A = prod_lhs[p];
            int ai = ntIndex(A);
            char *rhs = prod_rhs[p];

            char tmp[MAX_SET]; int tc = 0;
            computeFirstOfString(rhs, tmp, &tc);
            for (int i = 0; i < tc; i++)
                if (addToSet(FIRST[ai], &FIRST_count[ai], tmp[i])) changed = 1;
        }
    }
}

void computeFOLLOW() {
    memset(FOLLOW_count, 0, sizeof(FOLLOW_count));
    /* Rule 1: $ ∈ FOLLOW(start) */
    addToSet(FOLLOW[ntIndex(start_symbol)], &FOLLOW_count[ntIndex(start_symbol)], '$');

    int changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 0; p < prod_count; p++) {
            char A = prod_lhs[p];
            char *rhs = prod_rhs[p];
            int rlen = strlen(rhs);

            for (int i = 0; i < rlen; i++) {
                char B = rhs[i];
                if (!isNT(B)) continue;
                int bi = ntIndex(B);

                /* FIRST of rhs[i+1..] */
                char suffix[MAX_LEN];
                strncpy(suffix, rhs+i+1, MAX_LEN-1);
                suffix[MAX_LEN-1] = '\0';

                char tmp[MAX_SET]; int tc = 0;
                computeFirstOfString(suffix, tmp, &tc);

                int eps_in_suffix = 0;
                for (int j = 0; j < tc; j++) {
                    if (tmp[j] == '#') { eps_in_suffix = 1; continue; }
                    if (addToSet(FOLLOW[bi], &FOLLOW_count[bi], tmp[j])) changed = 1;
                }

                /* If ε in FIRST(suffix) or B is last, add FOLLOW(A) */
                if (eps_in_suffix || strlen(suffix) == 0) {
                    int ai = ntIndex(A);
                    for (int j = 0; j < FOLLOW_count[ai]; j++)
                        if (addToSet(FOLLOW[bi], &FOLLOW_count[bi], FOLLOW[ai][j])) changed = 1;
                }
            }
        }
    }
}

void printSet(char *set, int cnt) {
    printf("{ ");
    for (int i = 0; i < cnt; i++) {
        if (set[i] == '#') printf("ε ");
        else printf("%c ", set[i]);
    }
    printf("}");
}

int main() {
    printf("=== FIRST and FOLLOW Computation ===\n\n");
    printf("Use UPPERCASE for non-terminals, lowercase for terminals\n");
    printf("Use '#' for epsilon, '$' for end-of-input\n\n");

    printf("Enter start symbol: ");
    scanf(" %c", &start_symbol);
    printf("Enter number of productions: ");
    scanf("%d", &prod_count);
    getchar();
    printf("Format: A->alpha (e.g. E->TE' or A->#)\n");

    nt_count = 0;
    for (int i = 0; i < prod_count; i++) {
        char line[MAX_LEN];
        printf("Production %d: ", i+1);
        fgets(line, MAX_LEN, stdin);
        line[strcspn(line, "\n")] = '\0';
        prod_lhs[i] = line[0];
        strcpy(prod_rhs[i], line+3);

        /* Collect non-terminals */
        char A = line[0];
        int found = 0;
        for (int j = 0; j < nt_count; j++) if (non_terminals[j] == A) found = 1;
        if (!found) non_terminals[nt_count++] = A;
        for (int j = 3; line[j]; j++) {
            if (isNT(line[j])) {
                found = 0;
                for (int k = 0; k < nt_count; k++) if (non_terminals[k] == line[j]) found = 1;
                if (!found) non_terminals[nt_count++] = line[j];
            }
        }
    }

    computeFIRST();
    computeFOLLOW();

    printf("\n%-12s %-30s %-30s\n", "Non-Terminal", "FIRST", "FOLLOW");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < nt_count; i++) {
        printf("%-12c ", non_terminals[i]);
        printSet(FIRST[i], FIRST_count[i]);
        printf("\t\t");
        printSet(FOLLOW[i], FOLLOW_count[i]);
        printf("\n");
    }
    return 0;
}
