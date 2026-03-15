// A4Q1.c
// Disk scheduling: FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK
// COIS-3320 – Assignment 4

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REQUESTS  100
#define DISK_MIN      0
#define DISK_MAX      299   // cylinders 0 .. 299

// Utility: absolute value for ints
static int iabs(int x) {
    return (x < 0) ? -x : x;
}

// Utility: simple ascending sort (in-place) – selection sort is fine for 20 items
static void sort_array(int *arr, int n) {
    int i, j;
    for (i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}

// Utility: print sequence of requests as "a, b, c"
static void print_sequence(const int *seq, int n) {
    int i;
    for (i = 0; i < n; ++i) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", seq[i]);
    }
    printf("\n");
}

// Utility: compute total head movement given starting head and service order
static int compute_movement(const int *seq, int n, int start) {
    int total = 0;
    int curr = start;
    int i;
    for (i = 0; i < n; ++i) {
        total += iabs(seq[i] - curr);
        curr = seq[i];
    }
    return total;
}

// FCFS
static void run_fcfs(const int *requests, int n, int init_head) {
    printf("FCFS DISK SCHEDULING ALGORITHM:\n");
    print_sequence(requests, n);
    int total = compute_movement(requests, n, init_head);
    printf("FCFS - Total head movements = %d\n\n", total);
}

// SSTF
static void run_sstf(const int *requests, int n, int init_head) {
    int visited[MAX_REQUESTS] = {0};
    int seq[MAX_REQUESTS];
    int curr = init_head;
    int i, count = 0;

    while (count < n) {
        int idx = -1;
        int best_dist = 0;

        for (i = 0; i < n; ++i) {
            if (!visited[i]) {
                int dist = iabs(requests[i] - curr);
                if (idx == -1 || dist < best_dist) {
                    idx = i;
                    best_dist = dist;
                }
            }
        }

        visited[idx] = 1;
        seq[count++] = requests[idx];
        curr = requests[idx];
    }

    printf("SSTF DISK SCHEDULING ALGORITHM:\n");
    print_sequence(seq, n);
    int total = compute_movement(seq, n, init_head);
    printf("SSTF - Total head movements = %d\n\n", total);
}

// Helper: build LOOK / SCAN order for LEFT direction
static int build_left_scan_like(const int *sorted, int n, int init_head,
                                int *out_seq) {
    int i, idx = 0;
    // Left side (<= head) in descending order
    for (i = n - 1; i >= 0; --i) {
        if (sorted[i] <= init_head) {
            out_seq[idx++] = sorted[i];
        }
    }
    // Right side (> head) in ascending order
    for (i = 0; i < n; ++i) {
        if (sorted[i] > init_head) {
            out_seq[idx++] = sorted[i];
        }
    }
    return idx; // should be n
}

// Helper: build LOOK / SCAN order for RIGHT direction
static int build_right_scan_like(const int *sorted, int n, int init_head,
                                 int *out_seq) {
    int i, idx = 0;
    // Right side (>= head) in ascending order
    for (i = 0; i < n; ++i) {
        if (sorted[i] >= init_head) {
            out_seq[idx++] = sorted[i];
        }
    }
    // Left side (< head) in descending order
    for (i = n - 1; i >= 0; --i) {
        if (sorted[i] < init_head) {
            out_seq[idx++] = sorted[i];
        }
    }
    return idx; // should be n
}

// LOOK
static void run_look(const int *sorted, int n, int init_head, int go_left) {
    int seq[MAX_REQUESTS];
    int len;

    if (go_left) {
        len = build_left_scan_like(sorted, n, init_head, seq);
        printf("LOOK DISK SCHEDULING ALGORITHM\n");
    } else {
        len = build_right_scan_like(sorted, n, init_head, seq);
        printf("LOOK DISK SCHEDULING ALGORITHM\n");
    }

    print_sequence(seq, len);
    int total = compute_movement(seq, len, init_head);
    printf("LOOK - Total head movements = %d\n\n", total);
}

// SCAN
static void run_scan(const int *sorted, int n, int init_head, int go_left) {
    int seq[MAX_REQUESTS];
    int len;
    int total;
    int tmp_seq[MAX_REQUESTS + 2]; // may include endpoints

    if (go_left) {
        // LOOK-style sequence
        len = build_left_scan_like(sorted, n, init_head, seq);

        printf("SCAN DISK SCHEDULING ALGORITHM\n");
        print_sequence(seq, len);

        // For total movement, SCAN goes to cylinder 0 then reverses.
        int full_len = 0;
        int i;
        int curr = init_head;

        // move along left side down to smallest request
        for (i = 0; i < len; ++i) {
            if (seq[i] <= init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
        // ensure we have the smallest request at the end of this part
        // then go to 0
        if (full_len > 0 && tmp_seq[full_len - 1] != DISK_MIN) {
            tmp_seq[full_len++] = DISK_MIN;
        }

        // then from 0 jump to first right-side request (> init_head)
        for (i = 0; i < len; ++i) {
            if (seq[i] > init_head) {
                if (tmp_seq[full_len - 1] != seq[i]) {
                    tmp_seq[full_len++] = seq[i];
                }
            }
        }

        total = compute_movement(tmp_seq, full_len, init_head);
    } else {
        // RIGHT direction
        len = build_right_scan_like(sorted, n, init_head, seq);

        printf("SCAN DISK SCHEDULING ALGORITHM\n");
        print_sequence(seq, len);

        // For total movement, SCAN goes to DISK_MAX then reverses.
        int full_len = 0;
        int i;

        // right side (>= head) first
        for (i = 0; i < len; ++i) {
            if (seq[i] >= init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
        // go to DISK_MAX
        if (full_len > 0 && tmp_seq[full_len - 1] != DISK_MAX) {
            tmp_seq[full_len++] = DISK_MAX;
        }
        // then from DISK_MAX down into left side (< head)
        for (i = 0; i < len; ++i) {
            if (seq[i] < init_head) {
                if (tmp_seq[full_len - 1] != seq[i]) {
                    tmp_seq[full_len++] = seq[i];
                }
            }
        }

        total = compute_movement(tmp_seq, full_len, init_head);
    }

    printf("SCAN - Total head movements = %d\n\n", total);
}

// C-SCAN
static void run_cscan(const int *sorted, int n, int init_head, int go_left) {
    int seq[MAX_REQUESTS];
    int len;
    int tmp_seq[MAX_REQUESTS + 4];
    int full_len = 0;
    int i;
    int total;

    printf("C-SCAN DISK SCHEDULING ALGORITHM\n");

    if (go_left) {
        // For LEFT, like LOOK-left but then wrap from 0 to DISK_MAX
        len = build_left_scan_like(sorted, n, init_head, seq);
        print_sequence(seq, len);

        // From head to left side down to smallest request
        for (i = 0; i < len; ++i) {
            if (seq[i] <= init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
        // go to 0
        if (full_len > 0 && tmp_seq[full_len - 1] != DISK_MIN) {
            tmp_seq[full_len++] = DISK_MIN;
        }
        // jump to DISK_MAX
        tmp_seq[full_len++] = DISK_MAX;
        // then service right side (> init_head) descending (already in seq)
        for (i = 0; i < len; ++i) {
            if (seq[i] > init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
    } else {
        // RIGHT direction: LOOK-right order, but wrap from DISK_MAX to 0
        len = build_right_scan_like(sorted, n, init_head, seq);
        print_sequence(seq, len);

        // from head to right side
        for (i = 0; i < len; ++i) {
            if (seq[i] >= init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
        // go to DISK_MAX
        if (full_len > 0 && tmp_seq[full_len - 1] != DISK_MAX) {
            tmp_seq[full_len++] = DISK_MAX;
        }
        // jump to 0
        tmp_seq[full_len++] = DISK_MIN;
        // then service left side (< head) ascending
        for (i = 0; i < len; ++i) {
            if (seq[i] < init_head) {
                tmp_seq[full_len++] = seq[i];
            }
        }
    }

    total = compute_movement(tmp_seq, full_len, init_head);
    printf("C-SCAN - Total head movements = %d\n\n", total);
}

// C-LOOK
static void run_clook(const int *sorted, int n, int init_head, int go_left) {
    int seq[MAX_REQUESTS];
    int len;

    if (go_left) {
        len = build_left_scan_like(sorted, n, init_head, seq);
        printf("C-LOOK DISK SCHEDULING ALGORITHM\n");
    } else {
        len = build_right_scan_like(sorted, n, init_head, seq);
        printf("C-LOOK DISK SCHEDULING ALGORITHM\n");
    }

    print_sequence(seq, len);
    int total = compute_movement(seq, len, init_head);
    printf("C-LOOK - Total head movements = %d\n\n", total);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr,
                "Usage: %s <initial_head> <LEFT|RIGHT>\n", argv[0]);
        return 1;
    }

    int init_head = atoi(argv[1]);
    char *dir_str = argv[2];
    int go_left;

    if (strcmp(dir_str, "LEFT") == 0) {
        go_left = 1;
    } else if (strcmp(dir_str, "RIGHT") == 0) {
        go_left = 0;
    } else {
        fprintf(stderr, "Direction must be LEFT or RIGHT\n");
        return 1;
    }

    // Read requests from binary file
    FILE *fp = fopen("request.bin", "rb");
    if (!fp) {
        fp = fopen("requests.bin", "rb");
    }
    if (!fp) {
        perror("Cannot open request.bin or requests.bin");
        return 1;
    }

    int requests[MAX_REQUESTS];
    int n = 0;

    while (n < MAX_REQUESTS &&
           fread(&requests[n], sizeof(int), 1, fp) == 1) {
        n++;
    }
    fclose(fp);

    if (n <= 0) {
        fprintf(stderr, "No requests read from file.\n");
        return 1;
    }

    printf("Total requests = %d\n", n);
    printf("Initial Head Position: %d\n", init_head);
    printf("Direction of Head: %s\n\n", go_left ? "LEFT" : "RIGHT");

    // Make a copy and sort it
    int sorted[MAX_REQUESTS];
    int i;
    for (i = 0; i < n; ++i) {
        sorted[i] = requests[i];
    }
    sort_array(sorted, n);

    // Run each algorithm
    run_fcfs(requests, n, init_head);
    run_sstf(requests, n, init_head);
    run_scan(sorted, n, init_head, go_left);
    run_cscan(sorted, n, init_head, go_left);
    run_look(sorted, n, init_head, go_left);
    run_clook(sorted, n, init_head, go_left);

    return 0;
}

