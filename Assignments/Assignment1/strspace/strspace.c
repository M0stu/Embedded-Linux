#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -a \"string\"   # count all whitespace\n", prog);
    printf("Options:\n");
    printf("  -a    Count all whitespace characters\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int all_whitespace = 0;

    while ((opt = getopt(argc, argv, "ah")) != -1) {
        switch (opt) {
            case 'a': all_whitespace = 1; break;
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

    for (size_t i = 0; i < strlen(str); i++) {
        if ((all_whitespace && isspace((unsigned char)str[i])) ||
            (!all_whitespace && str[i] == ' ')) {
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}
