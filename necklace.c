#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N_STONES 4

/* * 5D Linearization Macro
 * Maps [Type][Z][R][T][S] to a single integer index.
 * We multiply by the "volume" of previous dimensions to skip blocks of memory.
 */
#define MEMO(type, iz, ir, it, is) \
    (memo_table[ \
        (iz) + \
        (ir) * dim_z + \
        (it) * dim_z * dim_r + \
        (is) * dim_z * dim_r * dim_t + \
        (type) * dim_z * dim_r * dim_t * dim_s \
    ])

/* Global "Antirez-style" flat memory */
static int *memo_table = NULL;
static int dim_z, dim_r, dim_t, dim_s;

typedef enum stone {
    Z_TYPE = 0,
    R_TYPE = 1,
    T_TYPE = 2,
    S_TYPE = 3
} stone;

/* Forward declarations for mutual recursion */
int fZ(int z, int r, int t, int s);
int fR(int z, int r, int t, int s);
int fT(int z, int r, int t, int s);
int fS(int z, int r, int t, int s);

/* Helper for maximum of two integers */
int max(int a, int b) {
    return (a > b) ? a : b;
}

/* -------------------------------------------------------------------------
 * Recursive Functions (The Logic)
 * ------------------------------------------------------------------------- */

int fZ(int z, int r, int t, int s) {
    /* Base case: No sapphire available to start this link */
    if (z <= 0) return 0;
    
    /* Check cache */
    if (MEMO(Z_TYPE, z, r, t, s) != -1) 
        return MEMO(Z_TYPE, z, r, t, s);

    int path_z = 0;
    int path_r = 0;
    int current_z = z - 1; /* We consume one Z */

    /* Z can be followed by Z or R */
    if (current_z > 0) path_z = fZ(current_z, r, t, s);
    if (r > 0)         path_r = fR(current_z, r, t, s);
    
    /* Result: 1 (this stone) + Max of next paths */
    return MEMO(Z_TYPE, z, r, t, s) = 1 + max(path_z, path_r); 
}

int fR(int z, int r, int t, int s) {
    if (r <= 0) return 0;
    
    if (MEMO(R_TYPE, z, r, t, s) != -1) 
        return MEMO(R_TYPE, z, r, t, s);

    int path_s = 0;
    int path_t = 0;
    int current_r = r - 1;

    /* R can be followed by S or T */
    if (s > 0) path_s = fS(z, current_r, t, s);
    if (t > 0) path_t = fT(z, current_r, t, s);
    
    return MEMO(R_TYPE, z, r, t, s) = 1 + max(path_s, path_t); 
}

int fT(int z, int r, int t, int s) {
    if (t <= 0) return 0;

    if (MEMO(T_TYPE, z, r, t, s) != -1) 
        return MEMO(T_TYPE, z, r, t, s);

    int path_z = 0;
    int path_r = 0;
    int current_t = t - 1;

    /* T can be followed by Z or R */
    if (z > 0) path_z = fZ(z, r, current_t, s);
    if (r > 0) path_r = fR(z, r, current_t, s);
    
    return MEMO(T_TYPE, z, r, t, s) = 1 + max(path_z, path_r); 
}

int fS(int z, int r, int t, int s) {
    if (s <= 0) return 0;

    if (MEMO(S_TYPE, z, r, t, s) != -1) 
        return MEMO(S_TYPE, z, r, t, s);

    int path_s = 0;
    int path_t = 0;
    int current_s = s - 1;

    /* S can be followed by S or T */
    if (current_s > 0) path_s = fS(z, r, t, current_s);
    if (t > 0)         path_t = fT(z, r, t, current_s);
    
    return MEMO(S_TYPE, z, r, t, s) = 1 + max(path_s, path_t); 
}

/* -------------------------------------------------------------------------
 * Reconstruction (Printing the Necklace)
 * ------------------------------------------------------------------------- */
void reconstruct(int type, int z, int r, int t, int s) {
    printf("Result Composition: ");
    
    int current_type = type;
    /* Get the max length we calculated earlier */
    int len = MEMO(type, z, r, t, s);

    while (len > 0) {
        /* Print and decrement current stone */
        switch (current_type) {
            case Z_TYPE: printf("Z "); z--; break;
            case R_TYPE: printf("R "); r--; break;
            case T_TYPE: printf("T "); t--; break;
            case S_TYPE: printf("S "); s--; break;
        }

        len--; 
        if (len == 0) break;

        /* Look ahead to find which neighbor has the correct remaining length */
        if (current_type == Z_TYPE || current_type == T_TYPE) {
            /* Can go to Z or R */
            if (z > 0 && MEMO(Z_TYPE, z, r, t, s) == len) current_type = Z_TYPE;
            else current_type = R_TYPE;
        }
        else { /* R or S */
            /* Can go to S or T */
            if (s > 0 && MEMO(S_TYPE, z, r, t, s) == len) current_type = S_TYPE;
            else current_type = T_TYPE;
        }
    }
    printf("\n");
}

/* -------------------------------------------------------------------------
 * Solver (The Manager)
 * ------------------------------------------------------------------------- */
void solve(int *stones) {
    /* Add 1 because if we have 5 stones, we need index 5 */
    dim_z = stones[0] + 1;        
    dim_r = stones[1] + 1;
    dim_t = stones[2] + 1;
    dim_s = stones[3] + 1;

    /* Total size: 4 types * (dimensions multiplied) */
    int total_size = 4 * dim_z * dim_r * dim_t * dim_s;

    memo_table = malloc(sizeof(int) * total_size);
    if (!memo_table) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    
    /* Initialize to -1 */
    memset(memo_table, -1, sizeof(int) * total_size);

    /* Run all 4 possible starts and pick the winner */
    int max_len = 0;
    int best_start = -1;

    int val;

    val = fZ(stones[0], stones[1], stones[2], stones[3]);
    if (val > max_len) { max_len = val; best_start = Z_TYPE; }

    val = fR(stones[0], stones[1], stones[2], stones[3]);
    if (val > max_len) { max_len = val; best_start = R_TYPE; }

    val = fT(stones[0], stones[1], stones[2], stones[3]);
    if (val > max_len) { max_len = val; best_start = T_TYPE; }

    val = fS(stones[0], stones[1], stones[2], stones[3]);
    if (val > max_len) { max_len = val; best_start = S_TYPE; }

    /* Output Results */
    printf("Max Length: %d\n", max_len);
    
    if (best_start != -1) {
        reconstruct(best_start, stones[0], stones[1], stones[2], stones[3]);
    } else {
        printf("Result Composition: (empty)\n");
    }

    free(memo_table);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        fprintf(stderr, "Error opening: %s\n", argv[1]);
        exit(1);
    }
    
    int n;
    if (fscanf(fp, "%d", &n) != 1) {
        fprintf(stderr, "Invalid input format\n");
        fclose(fp);
        exit(1);
    }
    
    int stones[N_STONES];
    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d %d %d %d", &stones[0], &stones[1], &stones[2], &stones[3]) != 4) {
            fprintf(stderr, "Invalid input format in line %d\n", i+2);
            fclose(fp);
            exit(1);
        }
        
        printf("Test Case %d: ", i+1);
        solve(stones);
    }
    
    fclose(fp);
    return 0;
}
