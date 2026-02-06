#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -l \"string\"  # list all digits found\n", prog);
    printf("Options:\n");
    printf("  -l    List all digits found\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int list_digits = 0;

    while ((opt = getopt(argc, argv, "lh")) != -1) {
        switch (opt) {
            case 'l': list_digits = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: no input provided\n");
        usage(argv[0]);
        return 1;
    }

    const char *str = argv[optind];
    int count = 0;

    if (list_digits) {
        printf("Digits: ");
        int first = 1;
        for (size_t i = 0; i < strlen(str); i++) {
            if (isdigit((unsigned char)str[i])) {
                if (!first) printf(" ");
                printf("%c", str[i]);
                first = 0;
                count++;
            }
        }
        if (first) printf("None"); // no digits found
        printf("\n");
    } else {
        for (size_t i = 0; i < strlen(str); i++) {
            if (isdigit((unsigned char)str[i])) count++;
        }
    }

    printf("%d digits\n", count);
    return 0;
}