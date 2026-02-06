#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"         # Convert string to hex\n", prog);
    printf("  %s -d \"hex1 hex2\"    # Decode hex to string\n", prog);
    printf("Options:\n");
    printf("  -d    Decode hex to string\n");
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
        // Decode hex to string
        for (int i = optind; i < argc; i++) {
            unsigned int val;
            if (sscanf(argv[i], "%x", &val) == 1) {
                printf("%c", (char)val);
            } else {
                fprintf(stderr, "Invalid hex value: %s\n", argv[i]);
                return 1;
            }
        }
        printf("\n");
    } else {
        // Encode string to hex
        char *str = argv[optind];
        for (int i = 0; str[i] != '\0'; i++) {
            printf("%02X", (unsigned char)str[i]);
            if (str[i+1] != '\0') printf(" ");
        }
        printf("\n");
    }

    return 0;
}
