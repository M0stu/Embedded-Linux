#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\" -n N       # Last N characters\n", prog);
    printf("  %s \"string\" -w N       # Last N words\n", prog);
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
    int len = strlen(str);

    if (n_chars > 0) {
        int start = len - n_chars;
        if (start < 0) start = 0;
        printf("%s\n", str + start);
    } else if (n_words > 0) {
        // Split into words
        char *words[1000]; // max 1000 words
        int count = 0;
        char *token = strtok(str, " \t");
        while (token != NULL) {
            words[count++] = token;
            token = strtok(NULL, " \t");
        }
        int start = count - n_words;
        if (start < 0) start = 0;
        for (int i = start; i < count; i++) {
            printf("%s", words[i]);
            if (i < count - 1) printf(" ");
        }
        printf("\n");
    } else {
        fprintf(stderr, "Error: specify -n or -w\n");
        usage(argv[0]);
        return 1;
    }

    return 0;
}
