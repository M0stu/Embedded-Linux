#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s num1 num2 num3 ...\n", prog);
    printf("  %s -f filename\n", prog);
    printf("Options:\n");
    printf("  -f    Read numbers from file\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    char *filename = NULL;

    while ((opt = getopt(argc, argv, "hf")) != -1) {
        switch(opt) {
            case 'h': usage(argv[0]); return 0;
            case 'f': filename = optarg; break;
            default: usage(argv[0]); return 1;
        }
    }

    long max_value = 0;
    int first_number = 1; // flag to handle first number

    if (filename) {
        FILE *file = fopen(filename, "r");
        if (!file) {
            perror("fopen");
            return 1;
        }

        char buffer[256];
        while (fscanf(file, "%255s", buffer) == 1) {
            char *endptr;
            long num = strtol(buffer, &endptr, 10);
            if (*endptr != '\0') continue; // skip invalid numbers
            if (first_number) {
                max_value = num;
                first_number = 0;
            } else if (num > max_value) {
                max_value = num;
            }
        }

        fclose(file);
    } else {
        for (int i = optind; i < argc; i++) {
            char *endptr;
            long num = strtol(argv[i], &endptr, 10);
            if (*endptr != '\0') continue; // skip invalid numbers
            if (first_number) {
                max_value = num;
                first_number = 0;
            } else if (num > max_value) {
                max_value = num;
            }
        }
    }

    if (first_number) {
        fprintf(stderr, "Error: no valid numbers provided\n");
        return 1;
    }

    printf("%ld\n", max_value);
    return 0;
}
