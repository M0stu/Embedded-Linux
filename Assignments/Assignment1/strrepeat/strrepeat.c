#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\" -n N\n", prog);
    printf("  %s \"string\" -n N -s \"sep\"\n", prog);
    printf("Options:\n");
    printf("  -n    Number of repetitions (required)\n");
    printf("  -s    Separator string (optional)\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[])
{
    int opt;
    int n = 0;
    const char *sep = "";

    while ((opt = getopt(argc, argv, "hn:s:")) != -1) {
        switch (opt) {
        case 'n':
            n = atoi(optarg);
            if (n < 1) {
                fprintf(stderr, "Error: -n must be >= 1\n");
                return 1;
            }
            break;
        case 's':
            sep = optarg;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: missing string argument\n");
        usage(argv[0]);
        return 1;
    }

    const char *str = argv[optind];

    for (int i = 0; i < n; i++) {
        fputs(str, stdout);
        if (i != n - 1) {
            fputs(sep, stdout);
        }
    }
    putchar('\n');

    return 0;
}
