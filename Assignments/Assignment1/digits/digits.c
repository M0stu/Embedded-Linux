#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number\n", prog);
    printf("  %s -s number  # sum of digits\n", prog);
    printf("Options:\n");
    printf("  -s    Sum of digits\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int sum_flag = 0;

    while ((opt = getopt(argc, argv, "sh")) != -1) {
        switch(opt) {
            case 's': sum_flag = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: number required\n");
        usage(argv[0]);
        return 1;
    }

    char *num_str = argv[optind];
    int count = 0, sum = 0;

    for (int i = 0; num_str[i] != '\0'; i++) {
        if (isdigit(num_str[i])) {
            count++;
            sum += num_str[i] - '0';
        }
    }

    if (sum_flag) printf("Sum: %d\n", sum);
    else printf("%d digits\n", count);

    return 0;
}
