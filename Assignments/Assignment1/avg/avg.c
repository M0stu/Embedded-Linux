#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s num1 num2 num3 ...\n", prog);
    printf("Options:\n");
    printf("  -i    Integer average\n");
    printf("  -f    Floating-point average (default)\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int integer_avg = 0; // default: float

    while ((opt = getopt(argc, argv, "ifh")) != -1) {
        switch(opt) {
            case 'i': integer_avg = 1; break;
            case 'f': integer_avg = 0; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: at least one number required\n");
        usage(argv[0]);
        return 1;
    }

    int count = 0;
    double sum = 0.0;

    for (int i = optind; i < argc; i++) {
        char *endptr;
        double num = strtod(argv[i], &endptr);
        if (*endptr != '\0') {
            fprintf(stderr, "Warning: ignoring non-numeric '%s'\n", argv[i]);
            continue;
        }
        sum += num;
        count++;
    }

    if (count == 0) {
        fprintf(stderr, "Error: no valid numbers provided\n");
        return 1;
    }

    if (integer_avg) {
        printf("%d\n", (int)(sum / count));
    } else {
        printf("%.2f\n", sum / count);
    }

    return 0;
}
