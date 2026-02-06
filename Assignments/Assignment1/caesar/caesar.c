#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"text\" -k N    # Encrypt/decrypt text with shift N\n", prog);
    printf("Options:\n");
    printf("  -k    Shift key (positive or negative)\n");
    printf("  -h    Show this help\n");
}

char shift_char(char c, int k) {
    if (isupper(c)) return 'A' + ( (c - 'A' + k + 26) % 26 );
    if (islower(c)) return 'a' + ( (c - 'a' + k + 26) % 26 );
    return c;
}

int main(int argc, char *argv[]) {
    int opt;
    int key = 0;

    while ((opt = getopt(argc, argv, "hk:")) != -1) {
        switch(opt) {
            case 'k': key = atoi(optarg); break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: text required\n");
        usage(argv[0]);
        return 1;
    }

    char *text = argv[optind];
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", shift_char(text[i], key));
    }
    printf("\n");

    return 0;
}
