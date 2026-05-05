/*
 * Lab 4: Elimination of Ambiguity, Left Recursion, and Left Factoring
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PRODS  20
#define MAX_LEN    100
#define MAX_SYMS   20

char lhs[MAX_PRODS];
char rhs[MAX_PRODS][MAX_LEN];
int prod_count = 0;

void readGrammar() {
    printf("Enter number of productions: ");
    scanf("%d", &prod_count);
    getchar();
    printf("Format: A->alpha (e.g. E->E+T or E->T)\n");
    for (int i = 0; i < prod_count; i++) {
        char line[MAX_LEN];
        printf("Production %d: ", i+1);
        fgets(line, MAX_LEN, stdin);
        line[strcspn(line, "\n")] = '\0';
        lhs[i] = line[0];
        strcpy(rhs[i], line+3);  /* skip A-> */
    }
}

void printGrammar(char l[], char r[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++)
        printf("  %c -> %s\n", l[i], r[i]);
}

/* ---- Left Recursion Elimination ---- */
/*
 * For each A with A -> Aα | β:
 *   Replace with A -> βA'   A' -> αA' | ε
 */
void eliminateLeftRecursion() {
    printf("\n=== Eliminating Left Recursion ===\n");
    printf("\nOriginal Grammar:\n");
    printGrammar(lhs, rhs, prod_count);

    char new_lhs[MAX_PRODS*2];
    char new_rhs[MAX_PRODS*2][MAX_LEN];
    int new_count = 0;

    /* Group productions by LHS */
    char done[MAX_PRODS] = {0};
    for (int i = 0; i < prod_count; i++) {
        if (done[i]) continue;
        char A = lhs[i];

        /* Collect all productions for A */
        char alpha[MAX_PRODS][MAX_LEN];  /* left-recursive parts */
        char beta[MAX_PRODS][MAX_LEN];   /* non-left-recursive parts */
        int alpha_cnt = 0, beta_cnt = 0;

        for (int j = i; j < prod_count; j++) {
            if (lhs[j] != A) continue;
            done[j] = 1;
            if (rhs[j][0] == A) {
                /* Left recursive: A -> Aα, extract α */
                strcpy(alpha[alpha_cnt++], rhs[j]+1);
            } else {
                strcpy(beta[beta_cnt++], rhs[j]);
            }
        }

        if (alpha_cnt == 0) {
            /* No left recursion — keep as is */
            for (int b = 0; b < beta_cnt; b++) {
                new_lhs[new_count] = A;
                strcpy(new_rhs[new_count++], beta[b]);
            }
        } else {
            /* Create A' */
            char Ap[3]; Ap[0] = A; Ap[1] = '\''; Ap[2] = '\0';
            /* A -> β A' */
            for (int b = 0; b < beta_cnt; b++) {
                new_lhs[new_count] = A;
                snprintf(new_rhs[new_count++], MAX_LEN, "%s%s", beta[b], Ap);
            }
            if (beta_cnt == 0) {
                new_lhs[new_count] = A;
                snprintf(new_rhs[new_count++], MAX_LEN, "%s", Ap);
            }
            /* A' -> α A' | ε */
            for (int a = 0; a < alpha_cnt; a++) {
                new_lhs[new_count] = '\'';   /* use ' as marker for A' */
                snprintf(new_rhs[new_count++], MAX_LEN, "%s%s", alpha[a], Ap);
            }
            new_lhs[new_count] = '\'';
            strcpy(new_rhs[new_count++], "ε");
        }
    }

    printf("\nAfter Eliminating Left Recursion:\n");
    for (int i = 0; i < new_count; i++) {
        if (new_lhs[i] == '\'') {
            /* find what A' it belongs to — simplified: print with previous A' */
            printf("  %c' -> %s\n", new_lhs[i-1] == '\'' ? new_lhs[i-2] : new_lhs[i-1], new_rhs[i]);
        } else {
            printf("  %c -> %s\n", new_lhs[i], new_rhs[i]);
        }
    }
}

/* ---- Left Factoring ---- */
/*
 * For A -> αβ | αγ:
 *   Replace with A -> αA'  A' -> β | γ
 */
void leftFactoring() {
    printf("\n=== Left Factoring ===\n");
    printf("\nOriginal Grammar:\n");
    printGrammar(lhs, rhs, prod_count);

    char new_lhs[MAX_PRODS*2];
    char new_rhs[MAX_PRODS*2][MAX_LEN];
    int new_count = 0;
    int prime_count = 0;

    char done[MAX_PRODS] = {0};
    for (int i = 0; i < prod_count; i++) {
        if (done[i]) continue;
        char A = lhs[i];

        /* Collect all productions for A */
        int indices[MAX_PRODS], cnt = 0;
        for (int j = i; j < prod_count; j++)
            if (lhs[j] == A) { indices[cnt++] = j; done[j] = 1; }

        /* Find common prefix among productions */
        int factored = 0;
        for (int a = 0; a < cnt && !factored; a++) {
            char *ra = rhs[indices[a]];
            if (strlen(ra) == 0) continue;

            /* Find all productions sharing prefix with ra */
            int match[MAX_PRODS], mcnt = 0;
            int prefix_len = 0;

            /* Find longest common prefix */
            int min_prefix = strlen(ra);
            int partners[MAX_PRODS], pcnt = 0;
            for (int b = 0; b < cnt; b++) {
                if (b == a) continue;
                char *rb = rhs[indices[b]];
                int k = 0;
                while (ra[k] && rb[k] && ra[k] == rb[k]) k++;
                if (k > 0) { partners[pcnt++] = b; if (k < min_prefix) min_prefix = k; }
            }
            prefix_len = min_prefix;

            if (pcnt == 0) {
                /* No common prefix with others */
                new_lhs[new_count] = A;
                strcpy(new_rhs[new_count++], ra);
                continue;
            }

            factored = 1;
            prime_count++;
            char Ap[4];
            snprintf(Ap, sizeof(Ap), "%c%d'", A, prime_count);

            /* A -> (common prefix) A' */
            char prefix[MAX_LEN];
            strncpy(prefix, ra, prefix_len);
            prefix[prefix_len] = '\0';
            new_lhs[new_count] = A;
            snprintf(new_rhs[new_count++], MAX_LEN, "%s%s", prefix, Ap);

            /* A' -> suffix_a | suffix_b | ... */
            /* suffix of ra */
            char suf[MAX_LEN];
            strcpy(suf, ra + prefix_len);
            new_lhs[new_count] = '*';  /* marker for A' */
            snprintf(new_rhs[new_count], MAX_LEN, "%s", strlen(suf)?suf:"ε");
            strcpy(new_rhs[new_count], Ap);  /* store Ap name as lhs marker */
            /* simplified output */
            new_lhs[new_count] = A;
            snprintf(new_rhs[new_count++], MAX_LEN, "[%s']->%s", Ap, strlen(suf)?suf:"ε");

            for (int p = 0; p < pcnt; p++) {
                char *rp = rhs[indices[partners[p]]];
                strcpy(suf, rp + prefix_len);
                new_lhs[new_count] = A;
                snprintf(new_rhs[new_count++], MAX_LEN, "[%s']->%s", Ap, strlen(suf)?suf:"ε");
            }

            /* mark partners as done */
            for (int p = 0; p < pcnt; p++) done[indices[partners[p]]] = 1;

            /* remaining unmatched */
            for (int b = 0; b < cnt; b++) {
                int is_partner = 0;
                for (int p = 0; p < pcnt; p++) if (b == partners[p]) is_partner = 1;
                if (b == a || is_partner) continue;
                new_lhs[new_count] = A;
                strcpy(new_rhs[new_count++], rhs[indices[b]]);
            }
        }
        if (!factored) {
            for (int a = 0; a < cnt; a++) {
                new_lhs[new_count] = A;
                strcpy(new_rhs[new_count++], rhs[indices[a]]);
            }
        }
    }

    printf("\nAfter Left Factoring:\n");
    for (int i = 0; i < new_count; i++) {
        if (new_rhs[i][0] == '[') {
            /* Extract A' name and suffix */
            char ap[10], suf[MAX_LEN];
            sscanf(new_rhs[i], "[%[^]]]->%s", ap, suf);
            printf("  %s -> %s\n", ap, suf);
        } else {
            printf("  %c -> %s\n", new_lhs[i], new_rhs[i]);
        }
    }
}

/* ---- Ambiguity Example ---- */
void ambiguityExample() {
    printf("\n=== Eliminating Ambiguity (Example: Dangling Else) ===\n");
    printf("\nAmbiguous Grammar:\n");
    printf("  stmt -> if expr then stmt\n");
    printf("        | if expr then stmt else stmt\n");
    printf("        | other\n");
    printf("\nUnambiguous Grammar (associating else with nearest if):\n");
    printf("  stmt        -> matched_stmt | open_stmt\n");
    printf("  matched_stmt -> if expr then matched_stmt else matched_stmt\n");
    printf("                | other\n");
    printf("  open_stmt   -> if expr then stmt\n");
    printf("                | if expr then matched_stmt else open_stmt\n");

    printf("\nAmbiguous Arithmetic Grammar:\n");
    printf("  E -> E + E | E * E | ( E ) | id\n");
    printf("\nUnambiguous (with precedence and associativity):\n");
    printf("  E  -> E + T | T\n");
    printf("  T  -> T * F | F\n");
    printf("  F  -> ( E ) | id\n");
}

int main() {
    int choice;
    printf("=== Grammar Transformation Tool ===\n");
    printf("1. Eliminate Left Recursion\n");
    printf("2. Left Factoring\n");
    printf("3. Ambiguity Examples\n");
    printf("4. All\n");
    printf("Choice: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 3) { ambiguityExample(); return 0; }
    if (choice == 4) { ambiguityExample(); }

    readGrammar();

    if (choice == 1 || choice == 4) eliminateLeftRecursion();
    if (choice == 2 || choice == 4) leftFactoring();

    return 0;
}
