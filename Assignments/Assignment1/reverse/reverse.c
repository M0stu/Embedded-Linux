#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number          # Reverse number\n", prog);
    printf("  %s -c number       # Check if palindrome\n", prog);
    printf("Options:\n");
    printf("  -c    Check if palindrome\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int check_palindrome = 0;

    while ((opt = getopt(argc, argv, "ch")) != -1) {
        switch(opt) {
            case 'c': check_palindrome = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: number required\n");
        usage(argv[0]);
        return 1;
    }

    char *num_str = argv[optind];
    int len = strlen(num_str);
    int start = 0;

    // Handle negative sign
    if (num_str[0] == '-') start = 1;

    if (check_palindrome) {
        int is_palindrome = 1;
        for (int i = start, j = len - 1; i < j; i++, j--) {
            if (num_str[i] != num_str[j]) {
                is_palindrome = 0;
                break;
            }
        }
        printf("%s\n", is_palindrome ? "Yes" : "No");
    } else {
        if (start) printf("-");
        for (int i = len - 1; i >= start; i--) {
            putchar(num_str[i]);
        }
        printf("\n");
    }

    return 0;
}
