#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"           # Extract numbers from string\n", prog);
    printf("  %s -s \"string\"        # Sum extracted numbers\n", prog);
    printf("Options:\n");
    printf("  -s    Sum extracted numbers\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int sum_mode = 0;

    while ((opt = getopt(argc, argv, "sh")) != -1) {
        switch(opt) {
            case 's': sum_mode = 1; break;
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
    int i = 0;
    double sum = 0;
    int first = 1;

    while (str[i] != '\0') {
        if (isdigit(str[i])) {
            char buffer[50];
            int j = 0;
            // Collect digits and decimal point
            while (isdigit(str[i]) || str[i]=='.') {
                buffer[j++] = str[i++];
            }
            buffer[j] = '\0';
            double val = atof(buffer);
            if (sum_mode) sum += val;
            else {
                if (!first) printf(", ");
                printf("%s", buffer);
                first = 0;
            }
        } else i++;
    }

    if (sum_mode) printf("Sum: %.2f\n", sum);
    else printf("\n");

    return 0;
}
