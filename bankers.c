#include <stdio.h>
#include <stdlib.h>
// gcc bankers.c -o bankers ./bankers input.txt
#define MAX_P 20   /* max processes          */
#define MAX_R 10   /* max resource types     */

static int n, m;                       /* processes, resource types */
static int available[MAX_R];
static int max_need[MAX_P][MAX_R];     /* Max        */
static int alloc[MAX_P][MAX_R];        /* Allocation */
static int need[MAX_P][MAX_R];         /* Need = Max - Allocation */

static FILE *in;                       /* stdin or input file */
static int interactive = 1;



static int read_int(const char *prompt, int lo, int hi)
{
    int v;
    for (;;) {
        if (interactive) printf("%s", prompt);
        if (fscanf(in, "%d", &v) != 1) {
            fprintf(stderr, "Input error / unexpected end of input.\n");
            exit(1);
        }
        if (v >= lo && v <= hi) return v;
        fprintf(stderr, "Value must be between %d and %d.\n", lo, hi);
        if (!interactive) exit(1);
    }
}

static void compute_need(void)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max_need[i][j] - alloc[i][j];
}

static void read_state(void)
{
    n = read_int("Enter number of processes (1-20): ", 1, MAX_P);
    m = read_int("Enter number of resource types (1-10): ", 1, MAX_R);

    if (interactive) printf("Enter Available vector (%d values):\n", m);
    for (int j = 0; j < m; j++)
        available[j] = read_int("  > ", 0, 1000000);

    if (interactive) printf("Enter Max matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        if (interactive) printf("  P%d: ", i);
        for (int j = 0; j < m; j++)
            max_need[i][j] = read_int("", 0, 1000000);
    }

    if (interactive) printf("Enter Allocation matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        if (interactive) printf("  P%d: ", i);
        for (int j = 0; j < m; j++) {
            alloc[i][j] = read_int("", 0, 1000000);
            if (alloc[i][j] > max_need[i][j]) {
                fprintf(stderr, "Error: Allocation[%d][%d] exceeds Max.\n", i, j);
                exit(1);
            }
        }
    }
    compute_need();
}





static void print_vec(const char *label, const int *v)
{
    printf("%s[", label);
    for (int j = 0; j < m; j++) printf("%s%d", j ? " " : "", v[j]);
    printf("]");
}

static void print_state(void)
{
    printf("\n+-------------------------------------------------------+\n");
    printf("| Proc |   Allocation   |      Max       |      Need      |\n");
    printf("+-------------------------------------------------------+\n");
    for (int i = 0; i < n; i++) {
        printf("|  P%-2d |", i);
        for (int k = 0; k < 3; k++) {
            int (*mat)[MAX_R] = (k == 0) ? alloc : (k == 1) ? max_need : need;
            printf(" ");
            for (int j = 0; j < m; j++) printf("%3d", mat[i][j]);
            for (int j = m; j < 5; j++) printf("   ");
            printf("|");
        }
        printf("\n");
    }
    printf("+-------------------------------------------------------+\n");
    print_vec("Available = ", available);
    printf("\n");
}


static int is_safe(int seq[], int verbose)
{
    int work[MAX_R];
    int finish[MAX_P] = {0};
    int count = 0;

    for (int j = 0; j < m; j++) work[j] = available[j];

    if (verbose) {
        printf("\n--- Safety Algorithm ---\n");
        print_vec("Work = Available = ", work);
        printf("\n");
    }

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;

            int ok = 1;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = 0; break; }

            if (ok) {
                if (verbose) {
                    printf("P%d: ", i);
                    print_vec("Need", need[i]);
                    printf(" <= ");
                    print_vec("Work", work);
                    printf("  -> can finish, releases ");
                    print_vec("", alloc[i]);
                    printf("\n");
                }
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                if (verbose) {
                    printf("     ");
                    print_vec("New Work = ", work);
                    printf("\n");
                }
                finish[i] = 1;
                seq[count++] = i;
                found = 1;
            }
        }
        if (!found) break;   
    }

    if (count == n) return 1;

    if (verbose) {
        printf("No remaining process can have its Need satisfied. Stuck: ");
        for (int i = 0; i < n; i++) if (!finish[i]) printf("P%d ", i);
        printf("\n");
    }
    return 0;
}

static void run_safety_check(void)
{
    int seq[MAX_P];
    print_state();
    if (is_safe(seq, 1)) {
        printf("\nResult: System is in a SAFE state.\nSafe sequence: <");
        for (int i = 0; i < n; i++) printf("P%d%s", seq[i], i < n - 1 ? " -> " : "");
        printf(">\n");
    } else {
        printf("\nResult: System is in an UNSAFE state (deadlock possible).\n");
    }
}



static void resource_request(void)
{
    int p, req[MAX_R];

    p = read_int("Enter process number making the request: ", 0, n - 1);
    printf("Enter request vector (%d values): ", m);
    for (int j = 0; j < m; j++) req[j] = read_int("", 0, 1000000);

    printf("\n--- Resource-Request Algorithm for P%d ---\n", p);
    print_vec("Request = ", req);
    printf("\n");

   
    for (int j = 0; j < m; j++) {
        if (req[j] > need[p][j]) {
            printf("DENIED: P%d has exceeded its maximum claim (Request > Need).\n", p);
            return;
        }
    }
    printf("Step 1: Request <= Need            OK\n");

    
    for (int j = 0; j < m; j++) {
        if (req[j] > available[j]) {
            printf("Step 2: Request <= Available       FAILED\n");
            printf("P%d must WAIT: resources not available.\n", p);
            return;
        }
    }
    printf("Step 2: Request <= Available       OK\n");


    for (int j = 0; j < m; j++) {
        available[j]  -= req[j];
        alloc[p][j]   += req[j];
        need[p][j]    -= req[j];
    }
    printf("Step 3: Tentatively allocated; checking safety...\n");

    int seq[MAX_P];
    if (is_safe(seq, 1)) {
        printf("\nRequest GRANTED. New safe sequence: <");
        for (int i = 0; i < n; i++) printf("P%d%s", seq[i], i < n - 1 ? " -> " : "");
        printf(">\n");
        print_state();
    } else {
      
        for (int j = 0; j < m; j++) {
            available[j]  += req[j];
            alloc[p][j]   -= req[j];
            need[p][j]    += req[j];
        }
        printf("\nRequest DENIED: granting it would leave the system UNSAFE. "
               "State rolled back; P%d must wait.\n", p);
    }
}

int main(int argc, char *argv[])
{
    in = stdin;
    if (argc > 1) {
        in = fopen(argv[1], "r");
        if (!in) { perror("Cannot open input file"); return 1; }
        interactive = 0;
    }

    printf("=== Banker's Algorithm - Deadlock Avoidance ===\n");
    read_state();

    if (!interactive) {          
        run_safety_check();
        fclose(in);
        return 0;
    }

    for (;;) {
        printf("\nMenu:\n"
               "  1. Show state & run safety algorithm\n"
               "  2. Make a resource request\n"
               "  3. Exit\n");
        int ch = read_int("Choice: ", 1, 3);
        if (ch == 1) run_safety_check();
        else if (ch == 2) resource_request();
        else break;
    }
    return 0;
}


