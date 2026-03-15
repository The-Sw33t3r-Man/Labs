// A4Q2.c
// Simulating a Flash Translation Layer (FTL)
// COIS-3320 – Assignment 4

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define BLOCK_SIZE_KB   4
#define TOTAL_SIZE_KB   2048        // 2048 KB
#define NUM_BLOCKS      (TOTAL_SIZE_KB / BLOCK_SIZE_KB)   // 512 blocks
#define LOGICAL_USED_KB 1024
#define NUM_LOGICAL     (LOGICAL_USED_KB / BLOCK_SIZE_KB) // 256 logical blocks
#define LIFE_SPAN       5           // each physical block can be written 5 times

// Reference strings: 22 strings, 10 numbers each (given in assignment)
#define NUM_STRINGS 22
#define STR_LEN     10

static const int reference_strings[NUM_STRINGS][STR_LEN] = {
    {  1,  1,  1,  2,  2,  3,  3,  3,  1,  1 },
    {  2,  2,  2,  2,  2, 10, 11, 11, 12,  1 },

    {134, 77,203, 12, 89,255, 47,163, 58,211},
    { 45,198, 27,120,  3,242, 76,151, 94,187},
    {222, 54, 11,193, 65,144,239, 37,200, 18},

    { 92,  8,216,174, 49,138,253, 67,102, 33},
    {183, 22,131,250, 79,  5,121,201,162, 40},
    {  9,111,170, 63,230,142, 32,184, 93,217},
    { 57,149,244, 14, 71,112,191, 99,129,224},
    { 25,233, 56,196,186, 64,145, 88,241,179},

    {152,115, 19,227, 84,  2,205, 46,108,159},
    {175, 59, 90,209,132,  7,202,125, 50,248},
    { 19, 28, 23, 13, 17, 30, 12, 21, 26, 10},
    { 22, 18, 25, 27, 15, 29, 24, 11, 16, 20},
    { 13, 19, 30, 22, 18, 17, 28, 25, 14, 23},

    { 16, 29, 11, 21, 20, 12, 15, 27, 30, 25},
    { 24, 10, 17, 28, 19, 22, 16, 13, 26, 18},
    { 27, 15, 30, 14, 12, 20, 11, 23, 28, 25},
    { 17, 24, 13, 19, 26, 21, 18, 16, 29, 30},
    { 20, 28, 11, 25, 23, 14, 12, 19, 27, 18},

    { 15, 17, 29, 10, 16, 22, 20, 28, 13, 30},
    { 26, 19, 14, 24, 18, 21, 25, 29, 15, 11}
};

// Create SSD.txt if it does not exist (size = 2048 KB)
static void ensure_ssd_file(void) {
    FILE *f = fopen("SSD.txt", "rb");
    if (f) {
        fclose(f);
        return; // already exists
    }

    f = fopen("SSD.txt", "wb");
    if (!f) {
        perror("Cannot create SSD.txt");
        exit(1);
    }

    // Seek to last byte and write one zero byte
    long last_byte = (long)TOTAL_SIZE_KB * 1024L - 1;
    if (fseek(f, last_byte, SEEK_SET) != 0) {
        perror("fseek failed when creating SSD.txt");
        fclose(f);
        exit(1);
    }
    unsigned char zero = 0;
    if (fwrite(&zero, 1, 1, f) != 1) {
        perror("fwrite failed when creating SSD.txt");
        fclose(f);
        exit(1);
    }
    fclose(f);
}

// Choose a physical block with the lowest write count (wear leveling)
// Skip dead blocks. Return -1 if no usable block remains.
static int choose_physical_block(const int *write_count, const int *dead) {
    int i;
    int best = -1;
    int best_count = INT_MAX;

    for (i = 0; i < NUM_BLOCKS; ++i) {
        if (!dead[i]) {
            if (write_count[i] < best_count) {
                best_count = write_count[i];
                best = i;
            }
        }
    }
    return best;
}

// Simulate a single run of FTL writes based on the reference strings.
// write_count and dead arrays must be initialized before calling.
static void simulate_ftl_run(int *write_count, int *dead) {
    int logical_to_physical[NUM_LOGICAL];
    int i;

    for (i = 0; i < NUM_LOGICAL; ++i) {
        logical_to_physical[i] = -1; // no mapping initially
    }

    // Go through each reference (logical write)
    int s, k;
    for (s = 0; s < NUM_STRINGS; ++s) {
        for (k = 0; k < STR_LEN; ++k) {
            int logical = reference_strings[s][k];

            // Logical block numbers in the assignment are 1-based;
            // map them into 0..(NUM_LOGICAL-1) range carefully.
            if (logical <= 0 || logical > NUM_LOGICAL) {
                // Ignore out-of-range logical blocks
                continue;
            }
            logical -= 1; // convert to 0-based index

            // Wear-leveling choice
            int phys = choose_physical_block(write_count, dead);
            if (phys == -1) {
                // No more usable blocks
                return;
            }

            // Update mapping: old physical block becomes obsolete (garbage)
            logical_to_physical[logical] = phys;

            // Simulate a write
            write_count[phys] += 1;
            if (write_count[phys] >= LIFE_SPAN) {
                dead[phys] = 1; // mark block as dead once it reaches lifespan
            }
        }
    }
}

// Print statistics about write distribution and dead blocks
static void print_distribution(const int *write_count, const int *dead) {
    int i;
    int used_blocks = 0;
    int min_w = INT_MAX;
    int max_w = 0;
    long total_w = 0;
    int dead_blocks = 0;

    printf("Block\tWrites\tStatus\n");
    for (i = 0; i < NUM_BLOCKS; ++i) {
        const char *status = "ALIVE";
        if (dead[i]) {
            status = "DEAD";
            dead_blocks++;
        }
        printf("%3d\t%6d\t%s\n", i, write_count[i], status);

        if (write_count[i] > 0) {
            used_blocks++;
            if (write_count[i] < min_w) {
                min_w = write_count[i];
            }
            if (write_count[i] > max_w) {
                max_w = write_count[i];
            }
            total_w += write_count[i];
        }
    }

    double avg = 0.0;
    if (used_blocks > 0) {
        avg = (double)total_w / (double)used_blocks;
    }

    printf("\nTotal used blocks: %d\n", used_blocks);
    printf("Total dead blocks: %d\n", dead_blocks);
    printf("Min writes (among used blocks): %d\n", (min_w == INT_MAX) ? 0 : min_w);
    printf("Max writes (among used blocks): %d\n", max_w);
    printf("Average writes per used block: %.2f\n", avg);

    if (used_blocks > 0 && (max_w - min_w) <= 1) {
        printf("Conclusion: write lifetime is very evenly distributed.\n");
    } else {
        printf("Conclusion: write lifetime is not perfectly even (some skew).\n");
    }
}

int main(void) {
    ensure_ssd_file();

    int write_count[NUM_BLOCKS];
    int dead[NUM_BLOCKS];
    int i;

    // First, run once to get one distribution for printing
    for (i = 0; i < NUM_BLOCKS; ++i) {
        write_count[i] = 0;
        dead[i] = 0;
    }
    simulate_ftl_run(write_count, dead);

    printf("==== FTL Write Distribution (Single Run) ====\n");
    print_distribution(write_count, dead);

    // Now run the full simulation 100 times and measure time
    clock_t start = clock();

    for (i = 0; i < 100; ++i) {
        int wc[NUM_BLOCKS];
        int d[NUM_BLOCKS];
        int j;
        for (j = 0; j < NUM_BLOCKS; ++j) {
            wc[j] = 0;
            d[j] = 0;
        }
        simulate_ftl_run(wc, d);
    }

    clock_t end = clock();
    double elapsed = (double)(end - start) / (double)CLOCKS_PER_SEC;

    printf("\nTotal running time for 100 simulations: %.6f seconds\n", elapsed);

    return 0;
}
