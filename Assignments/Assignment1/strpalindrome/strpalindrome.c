#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -i \"string\"\n", prog);
    printf("Options:\n");
    printf("  -i    Case-insensitive check\n");
    printf("  -h    Show this help\n");
}

int is_palindrome(const char *str, int case_insensitive) {
    size_t left = 0;
    size_t right = strlen(str) - 1;

    while (left < right) {
        char c1 = str[left];
        char c2 = str[right];
        if (case_insensitive) {
            c1 = tolower((unsigned char)c1);
            c2 = tolower((unsigned char)c2);
        }
        if (c1 != c2) return 0; // not palindrome
        left++;
        right--;
    }
    return 1; // palindrome
}

int main(int argc, char *argv[]) {
    int opt;
    int case_insensitive = 0;

    while ((opt = getopt(argc, argv, "ih")) != -1) {
        switch(opt) {
            case 'i': case_insensitive = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: no input provided\n");
        usage(argv[0]);
        return 1;
    }

    const char *input = argv[optind];

    if (is_palindrome(input, case_insensitive)) {
        printf("Yes, palindrome\n");
    } else {
        printf("Not palindrome\n");
    }

    return 0;
}
