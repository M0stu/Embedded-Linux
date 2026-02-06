#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\" -n N       # First N characters\n", prog);
    printf("  %s \"string\" -w N       # First N words\n", prog);
    printf("Options:\n");
    printf("  -n    Number of characters\n");
    printf("  -w    Number of words\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int n_chars = -1;
    int n_words = -1;

    while ((opt = getopt(argc, argv, "hn:w:")) != -1) {
        switch(opt) {
            case 'n': n_chars = atoi(optarg); break;
            case 'w': n_words = atoi(optarg); break;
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

    if (n_chars > 0) {
        for (int i = 0; i < n_chars && str[i] != '\0'; i++) printf("%c", str[i]);
        printf("\n");
    } else if (n_words > 0) {
        int words = 0;
        int i = 0;
        while (str[i] != '\0' && words < n_words) {
            printf("%c", str[i]);
            if (str[i] == ' ' || str[i] == '\t') {
                words++;
                // Skip multiple spaces
                while (str[i+1] == ' ' || str[i+1] == '\t') i++;
            }
            i++;
        }
        printf("\n");
    } else {
        fprintf(stderr, "Error: specify -n or -w\n");
        usage(argv[0]);
        return 1;
    }

    return 0;
}
