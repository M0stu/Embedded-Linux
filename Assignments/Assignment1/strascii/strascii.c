#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"         # Show ASCII values\n", prog);
    printf("  %s -d val1 val2 ...  # Decode ASCII values to characters\n", prog);
    printf("Options:\n");
    printf("  -d    Decode ASCII value to character\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int decode = 0;

    while ((opt = getopt(argc, argv, "dh")) != -1) {
        switch(opt) {
            case 'd': decode = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: input required\n");
        usage(argv[0]);
        return 1;
    }

    if (decode) {
        for (int i = optind; i < argc; i++) {
            int val = atoi(argv[i]);
            printf("%c ", val);
        }
        printf("\n");
    } else {
        char *str = argv[optind];
        for (int i = 0; str[i] != '\0'; i++) {
            printf("%c=%d", str[i], (int)str[i]);
            if (str[i+1] != '\0') printf(", ");
        }
        printf("\n");
    }

    return 0;
}
