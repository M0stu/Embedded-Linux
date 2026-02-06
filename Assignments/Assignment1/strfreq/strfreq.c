#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CHAR 256

typedef struct {
    char c;
    int count;
} CharFreq;

int cmp_char(const void *a, const void *b) {
    return ((CharFreq*)a)->c - ((CharFreq*)b)->c;
}

int cmp_freq(const void *a, const void *b) {
    int diff = ((CharFreq*)b)->count - ((CharFreq*)a)->count;
    if (diff == 0) return ((CharFreq*)a)->c - ((CharFreq*)b)->c;
    return diff;
}

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("Options:\n");
    printf("  -s    Sort by character\n");
    printf("  -f    Sort by frequency\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int sort_char = 0, sort_freq = 0;

    while ((opt = getopt(argc, argv, "sfh")) != -1) {
        switch(opt) {
            case 's': sort_char = 1; break;
            case 'f': sort_freq = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: string required\n");
        usage(argv[0]);
        return 1;
    }

    char *str = argv[optind];
    int freq[MAX_CHAR] = {0};

    // Count frequency
    for (int i = 0; str[i] != '\0'; i++) freq[(unsigned char)str[i]]++;

    // Collect non-zero counts
    CharFreq arr[MAX_CHAR];
    int n = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i] > 0) {
            arr[n].c = i;
            arr[n].count = freq[i];
            n++;
        }
    }

    // Sort if requested
    if (sort_char) qsort(arr, n, sizeof(CharFreq), cmp_char);
    else if (sort_freq) qsort(arr, n, sizeof(CharFreq), cmp_freq);

    // Print
    for (int i = 0; i < n; i++) {
        printf("%c:%d", arr[i].c, arr[i].count);
        if (i < n-1) printf(", ");
    }
    printf("\n");

    return 0;
}
