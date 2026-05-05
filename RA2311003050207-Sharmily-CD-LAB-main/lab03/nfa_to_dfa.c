/*
 * Lab 3: Conversion from NFA to DFA
 * Uses Subset Construction Algorithm
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STATES   20
#define MAX_SYMBOLS  10
#define MAX_DFA      50
#define EPSILON      'e'

/* NFA definition */
int nfa[MAX_STATES][MAX_SYMBOLS][MAX_STATES];
int nfa_trans_count[MAX_STATES][MAX_SYMBOLS];
int nfa_states, nfa_symbols;
char symbols[MAX_SYMBOLS];
int nfa_start, nfa_final[MAX_STATES], nfa_final_count;

/* DFA definition */
typedef struct {
    int states[MAX_STATES];
    int count;
} StateSet;

StateSet dfa_sets[MAX_DFA];
int dfa_trans[MAX_DFA][MAX_SYMBOLS];
int dfa_count = 0;
int dfa_final[MAX_DFA];

/* Epsilon closure */
void epsilonClosure(int *states, int count, int *closure, int *ccount) {
    int stack[MAX_STATES], top = -1;
    int visited[MAX_STATES] = {0};

    *ccount = 0;
    for (int i = 0; i < count; i++) {
        closure[(*ccount)++] = states[i];
        stack[++top] = states[i];
        visited[states[i]] = 1;
    }

    int eps_idx = -1;
    for (int i = 0; i < nfa_symbols; i++)
        if (symbols[i] == EPSILON) { eps_idx = i; break; }

    while (top >= 0) {
        int s = stack[top--];
        if (eps_idx == -1) continue;
        for (int i = 0; i < nfa_trans_count[s][eps_idx]; i++) {
            int next = nfa[s][eps_idx][i];
            if (!visited[next]) {
                visited[next] = 1;
                closure[(*ccount)++] = next;
                stack[++top] = next;
            }
        }
    }
}

/* Move: states reachable from set on symbol */
void move(int *states, int count, int sym_idx, int *result, int *rcount) {
    int visited[MAX_STATES] = {0};
    *rcount = 0;
    for (int i = 0; i < count; i++) {
        int s = states[i];
        for (int j = 0; j < nfa_trans_count[s][sym_idx]; j++) {
            int next = nfa[s][sym_idx][j];
            if (!visited[next]) {
                visited[next] = 1;
                result[(*rcount)++] = next;
            }
        }
    }
}

int setsEqual(StateSet *a, StateSet *b) {
    if (a->count != b->count) return 0;
    for (int i = 0; i < a->count; i++) {
        int found = 0;
        for (int j = 0; j < b->count; j++)
            if (a->states[i] == b->states[j]) { found = 1; break; }
        if (!found) return 0;
    }
    return 1;
}

int findOrAdd(StateSet *s) {
    for (int i = 0; i < dfa_count; i++)
        if (setsEqual(&dfa_sets[i], s)) return i;
    dfa_sets[dfa_count] = *s;
    return dfa_count++;
}

int isFinal(StateSet *s) {
    for (int i = 0; i < s->count; i++)
        for (int j = 0; j < nfa_final_count; j++)
            if (s->states[i] == nfa_final[j]) return 1;
    return 0;
}

void subsetConstruction() {
    int sym_indices[MAX_SYMBOLS];
    int real_count = 0;
    for (int i = 0; i < nfa_symbols; i++)
        if (symbols[i] != EPSILON) sym_indices[real_count++] = i;

    /* Start: epsilon-closure of NFA start */
    StateSet start;
    int tmp[MAX_STATES] = {nfa_start};
    epsilonClosure(tmp, 1, start.states, &start.count);

    dfa_count = 0;
    memset(dfa_trans, -1, sizeof(dfa_trans));
    findOrAdd(&start);

    int queue[MAX_DFA], qhead = 0, qtail = 0;
    queue[qtail++] = 0;

    while (qhead < qtail) {
        int cur = queue[qhead++];
        dfa_final[cur] = isFinal(&dfa_sets[cur]);

        for (int si = 0; si < real_count; si++) {
            int sym_idx = sym_indices[si];
            int moved[MAX_STATES], mcount;
            move(dfa_sets[cur].states, dfa_sets[cur].count, sym_idx, moved, &mcount);
            if (mcount == 0) continue;

            StateSet closure;
            epsilonClosure(moved, mcount, closure.states, &closure.count);

            int idx = findOrAdd(&closure);
            dfa_trans[cur][si] = idx;

            /* Check if new */
            int isnew = 1;
            for (int q = 0; q < qhead + (qtail - qhead); q++)
                if (queue[q] == idx) { isnew = 0; break; }
            if (isnew && idx == dfa_count - 1) queue[qtail++] = idx;
        }
    }
}

void printSet(StateSet *s) {
    printf("{");
    for (int i = 0; i < s->count; i++) {
        if (i) printf(",");
        printf("q%d", s->states[i]);
    }
    printf("}");
}

int sym_indices_real[MAX_SYMBOLS];
int real_sym_count;

int main() {
    printf("=== NFA to DFA Conversion (Subset Construction) ===\n\n");

    printf("Enter number of NFA states: ");
    scanf("%d", &nfa_states);
    printf("Enter start state (0-indexed): ");
    scanf("%d", &nfa_start);
    printf("Enter number of final states: ");
    scanf("%d", &nfa_final_count);
    printf("Enter final states: ");
    for (int i = 0; i < nfa_final_count; i++) scanf("%d", &nfa_final[i]);

    printf("Enter number of input symbols (include 'e' for epsilon if any): ");
    scanf("%d", &nfa_symbols);
    printf("Enter symbols (e.g.: a b e): ");
    for (int i = 0; i < nfa_symbols; i++) scanf(" %c", &symbols[i]);

    memset(nfa_trans_count, 0, sizeof(nfa_trans_count));
    printf("\nEnter transitions (-1 to stop):\n");
    printf("Format: from_state symbol to_state\n");

    int fs, ts; char sym;
    while (1) {
        printf("  Transition: ");
        scanf("%d", &fs);
        if (fs == -1) break;
        scanf(" %c %d", &sym, &ts);
        int si = -1;
        for (int i = 0; i < nfa_symbols; i++) if (symbols[i] == sym) { si = i; break; }
        if (si >= 0) nfa[fs][si][nfa_trans_count[fs][si]++] = ts;
    }

    /* Identify real (non-epsilon) symbols */
    real_sym_count = 0;
    for (int i = 0; i < nfa_symbols; i++)
        if (symbols[i] != EPSILON) sym_indices_real[real_sym_count++] = i;

    subsetConstruction();

    printf("\n=== DFA Transition Table ===\n");
    printf("%-6s %-20s", "State", "NFA States");
    for (int i = 0; i < real_sym_count; i++) printf("  %-6c", symbols[sym_indices_real[i]]);
    printf("  Final\n");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < dfa_count; i++) {
        printf("D%-5d ", i);
        printSet(&dfa_sets[i]);
        /* pad */
        int pad = 20;
        for (int j = 0; j < dfa_sets[i].count; j++) pad -= (dfa_sets[i].states[j] > 9 ? 4 : 3);
        pad -= 2;
        while (pad-- > 0) printf(" ");

        for (int si = 0; si < real_sym_count; si++) {
            if (dfa_trans[i][si] == -1) printf("  %-6s", "∅");
            else printf("  D%-4d", dfa_trans[i][si]);
        }
        printf("  %s\n", dfa_final[i] ? "Yes" : "No");
    }

    printf("\nDFA Start State : D0\n");
    printf("DFA Final States: ");
    for (int i = 0; i < dfa_count; i++) if (dfa_final[i]) printf("D%d ", i);
    printf("\n");
    return 0;
}
